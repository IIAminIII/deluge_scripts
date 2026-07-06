// ============================================================================
// Function: Create_Books_Estimate
// Trigger: Workflow on Deal stage = "QUOTED"
// Purpose: Creates a Zoho Books Estimate (Draft) from CRM Deal
// ============================================================================

// -------------------- CONFIGURATION --------------------
books_conn = "books_connection"; // Replace with your connection name
default_org_id = "";             // Leave blank to auto-discover, or hardcode if single org

// -------------------- MAIN LOGIC --------------------
deal_id = deal.get("id");
deal_name = ifnull(deal.get("Deal_Name"), "Untitled Deal");

// Idempotency check: Skip if estimate already created
existing_estimate_id = deal.get("Books_Estimate_ID_c");
if (!isnull(existing_estimate_id) && existing_estimate_id != "")
{
    info "Estimate already exists: " + existing_estimate_id;
    return {"status" : "skipped", "message" : "Estimate already created", "estimate_id" : existing_estimate_id};
}

// Get or discover Books organization ID
org_id = ifnull(deal.get("Books_Contact_ID_c"), default_org_id);
if (isnull(org_id) || org_id == "")
{
    org_id = get_books_org_id(books_conn);
    if (isnull(org_id))
    {
        return {"status" : "error", "message" : "Failed to discover Books organization ID"};
    }
    // Cache org ID on deal for future calls
    update_deal = zoho.crm.updateRecord("Deals", deal_id, {"Books_Contact_ID_c" : org_id});
}

// Get/Create Books Contact from CRM Account
account_id = deal.get("Account_Name").get("id");
account_info = zoho.crm.getRecordById("Accounts", account_id);
account_name = ifnull(account_info.get("Account_Name"), "Unknown Customer");
account_email = account_info.get("Email");

// Fallback: Try contact email if account email missing
if (isnull(account_email) || account_email == "")
{
    contact_id = deal.get("Contact_Name");
    if (!isnull(contact_id))
    {
        contact_info = zoho.crm.getRecordById("Contacts", contact_id.get("id"));
        account_email = contact_info.get("Email");
    }
}

if (isnull(account_email) || account_email == "")
{
    return {"status" : "error", "message" : "No email found for Account/Contact. Cannot create Books contact."};
}

// Ensure Books contact exists
books_contact_id = ensure_books_contact(books_conn, org_id, account_name, account_email);
if (isnull(books_contact_id))
{
    return {"status" : "error", "message" : "Failed to create/find Books contact"};
}

// Extract line items from Deal products
line_items = extract_deal_line_items(deal);
if (line_items.size() == 0)
{
    return {"status" : "error", "message" : "No line items found in Deal. Add products or Amount."};
}

// Build Estimate payload
estimate_payload = Map();
estimate_payload.put("customer_id", books_contact_id);
estimate_payload.put("estimate_number", "EST-" + deal_id); // Optional: customize numbering
estimate_payload.put("reference_number", deal_id);
estimate_payload.put("date", zoho.currentdate.toString("yyyy-MM-dd"));
estimate_payload.put("expiry_date", zoho.currentdate.addDay(30).toString("yyyy-MM-dd")); // 30 days validity
estimate_payload.put("line_items", line_items);
estimate_payload.put("notes", "Generated from CRM Deal: " + deal_name);
// estimate_payload.put("discount", 0); // Add discount logic if needed
// estimate_payload.put("tax_id", ""); // Map CRM tax → Books tax if needed

// Call Books API to create estimate
create_url = "https://www.zohoapis.com/books/v3/estimates?organization_id=" + org_id;
headers = {"Content-Type" : "application/json"};
create_response = invokeurl
    [url:create_url
              type:POST
        parameters:estimate_payload.toString()
        connection:books_conn
           headers:headers];

info "Books Estimate Create Response: " + create_response;

// Handle response
if (create_response.get("code") == 0)
{
    estimate = create_response.get("estimate");
    estimate_id = estimate.get("estimate_id");
    estimate_number = estimate.get("estimate_number");

    // Update Deal with Books Estimate ID
    update_map = Map();
    update_map.put("Books_Estimate_ID_c", estimate_id);
    update_map.put("Books_Contact_ID_c", books_contact_id);
    update_deal = zoho.crm.updateRecord("Deals", deal_id, update_map);

    info "Estimate created successfully: " + estimate_number;
    return {"status" : "success", "estimate_id" : estimate_id, "estimate_number" : estimate_number};
}
else
{
    error_msg = ifnull(create_response.get("message"), "Unknown error creating estimate");
    info "Error creating estimate: " + error_msg;
    return {"status" : "error", "message" : error_msg, "raw_response" : create_response};
}

// -------------------- HELPER FUNCTIONS --------------------

// Get Books Organization ID (auto-discover first org)
Map get_books_org_id(String connection_name)
{
    org_url = "https://www.zohoapis.com/books/v3/organizations";
    org_response = invokeurl
        [url:org_url
                  type:GET
            connection:connection_name];

    if (org_response.get("code") == 0)
    {
        orgs = org_response.get("organizations");
        if (orgs.size() > 0)
        {
            return orgs.get(0).get("organization_id");
        }
    }
    return null;
}

// Ensure Books Contact exists (search by email, create if not found)
String ensure_books_contact(String connection_name, String org_id, String contact_name, String email)
{
    // Search for existing contact by email
    search_url = "https://www.zohoapis.com/books/v3/contacts?organization_id=" + org_id + "&email=" + encodeUrl(email);
    search_response = invokeurl
        [url:search_url
                  type:GET
            connection:connection_name];

    if (search_response.get("code") == 0)
    {
        contacts = search_response.get("contacts");
        if (contacts.size() > 0)
        {
            return contacts.get(0).get("contact_id");
        }
    }

    // Contact not found, create new
    create_contact_url = "https://www.zohoapis.com/books/v3/contacts?organization_id=" + org_id;
    contact_payload = Map();
    contact_payload.put("contact_name", contact_name);
    contact_payload.put("contact_type", "customer");
    contact_payload.put("contact_persons", [ {"email" : email, "is_primary_contact" : true} ]);

    create_contact_response = invokeurl
        [url:create_contact_url
                  type:POST
            parameters:contact_payload.toString()
            connection:connection_name];

    if (create_contact_response.get("code") == 0)
    {
        return create_contact_response.get("contact").get("contact_id");
    }

    return null;
}

// Extract line items from Deal product subform
List extract_deal_line_items(Map deal_record)
{
    line_items = List();

    // Try multiple common product subform field names
    product_field_names = {"Product_Details", "Products", "Quoted_Items", "Dealer_Products"};
    products = null;

    for each
        field_name in product_field_names
        {
            products = deal_record.get(field_name);
            if (!isnull(products) && products.size() > 0)
            {
                break;
            }
        }

    // If products found, map to Books line items
    if (!isnull(products) && products.size() > 0)
    {
        for each
            product in products
            {
                line_item = Map();

                // Product name (handle lookup vs text field)
                product_name = product.get("product");
                if (!isnull(product_name) && product_name.containKey("name"))
                {
                    line_item.put("name", product_name.get("name"));
                }
                else if (!isnull(product_name))
                {
                    line_item.put("name", product_name.toString());
                }
                else
                {
                    line_item.put("name", "Product/Service");
                }

                // Description (optional)
                description = ifnull(product.get("product_description"), "");
                if (description != "")
                {
                    line_item.put("description", description);
                }

                // Quantity
                quantity = ifnull(product.get("quantity"), 1);
                line_item.put("quantity", quantity);

                // Rate (unit price) - try multiple field names
                rate = product.get("list_price");
                if (isnull(rate))
                {
                    rate = product.get("unit_price");
                }
                if (isnull(rate))
                {
                    rate = product.get("price");
                }
                if (isnull(rate))
                {
                    rate = 0;
                }
                line_item.put("rate", rate);

                // Item total (optional, Books calculates if not provided)
                item_total = product.get("total");
                if (isnull(item_total))
                {
                    item_total = product.get("amount");
                }
                if (!isnull(item_total))
                {
                    line_item.put("item_total", item_total);
                }

                line_items.add(line_item);
            }
    }
    else
    {
        // Fallback: Create single line item from Deal Amount
        deal_amount = deal_record.get("Amount");
        if (!isnull(deal_amount) && deal_amount > 0)
        {
            fallback_item = Map();
            fallback_item.put("name", deal_record.get("Deal_Name"));
            fallback_item.put("quantity", 1);
            fallback_item.put("rate", deal_amount);
            line_items.add(fallback_item);
        }
    }

    return line_items;
}