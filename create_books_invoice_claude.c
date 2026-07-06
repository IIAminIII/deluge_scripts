// ============================================================================
// Function: Create_Books_Invoice
// Trigger: Workflow on Deal stage = "INVOICED"
// Purpose: Creates/converts Zoho Books Invoice from Estimate or Deal
// ============================================================================

// -------------------- CONFIGURATION --------------------
books_conn = "books_connection";
default_org_id = "";
invoice_mode = "draft"; // Options: "draft" or "sent"

// -------------------- MAIN LOGIC --------------------
deal_id = deal.get("id");
deal_name = ifnull(deal.get("Deal_Name"), "Untitled Deal");

// Idempotency check
existing_invoice_id = deal.get("Books_Invoice_ID__c");
if(!isnull(existing_invoice_id) && existing_invoice_id != "")
{
    info "Invoice already exists: " + existing_invoice_id;
    return {"status":"skipped","message":"Invoice already created","invoice_id":existing_invoice_id};
}

// Get org ID
org_id = ifnull(deal.get("Books_Organization_ID__c"), default_org_id);
if(isnull(org_id) || org_id == "")
{
    org_id = get_books_org_id(books_conn);
    if(isnull(org_id))
    {
        return {"status":"error","message":"Failed to discover Books organization ID"};
    }
}

// Check if Estimate exists - prefer converting estimate to invoice
estimate_id = deal.get("Books_Estimate_ID__c");
invoice_id = null;
invoice_number = null;

if(!isnull(estimate_id) && estimate_id != "")
{
    // Method 1: Convert Estimate to Invoice (recommended for quote-to-invoice flow)
    info "Converting Estimate " + estimate_id + " to Invoice";
    convert_url = "https://www.zohoapis.com/books/v3/estimates/" + estimate_id + "/convertto/invoice?organization_id=" + org_id;
    
    convert_response = invokeurl
    [
        url: convert_url
        type: POST
        connection: books_conn
    ];
    
    info "Convert Estimate Response: " + convert_response;
    
    if(convert_response.get("code") == 0)
    {
        invoice = convert_response.get("invoice");
        invoice_id = invoice.get("invoice_id");
        invoice_number = invoice.get("invoice_number");
    }
    else
    {
        error_msg = ifnull(convert_response.get("message"), "Failed to convert estimate");
        info "Warning: " + error_msg + ". Falling back to creating invoice from scratch.";
    }
}

// Method 2: Create invoice from scratch if estimate conversion failed or doesn't exist
if(isnull(invoice_id))
{
    info "Creating Invoice from Deal line items";
    
    // Get Books contact
    books_contact_id = deal.get("Books_Contact_ID__c");
    if(isnull(books_contact_id) || books_contact_id == "")
    {
        // Re-ensure contact exists
        account_id = deal.get("Account_Name").get("id");
        account_info = zoho.crm.getRecordById("Accounts", account_id);
        account_name = ifnull(account_info.get("Account_Name"), "Unknown Customer");
        account_email = account_info.get("Email");
        
        if(isnull(account_email) || account_email == "")
        {
            contact_id = deal.get("Contact_Name");
            if(!isnull(contact_id))
            {
                contact_info = zoho.crm.getRecordById("Contacts", contact_id.get("id"));
                account_email = contact_info.get("Email");
            }
        }
        
        if(isnull(account_email) || account_email == "")
        {
            return {"status":"error","message":"No email found for Account/Contact"};
        }
        
        books_contact_id = ensure_books_contact(books_conn, org_id, account_name, account_email);
        if(isnull(books_contact_id))
        {
            return {"status":"error","message":"Failed to create/find Books contact"};
        }
    }
    
    // Extract line items
    line_items = extract_deal_line_items(deal);
    if(line_items.size() == 0)
    {
        return {"status":"error","message":"No line items found in Deal"};
    }
    
    // Build Invoice payload
    invoice_payload = Map();
    invoice_payload.put("customer_id", books_contact_id);
    invoice_payload.put("invoice_number", "INV-" + deal_id);
    invoice_payload.put("reference_number", deal_id);
    invoice_payload.put("date", zoho.currentdate.toString("yyyy-MM-dd"));
    invoice_payload.put("due_date", zoho.currentdate.addDay(15).toString("yyyy-MM-dd")); // Net 15
    invoice_payload.put("line_items", line_items);
    invoice_payload.put("notes", "Generated from CRM Deal: " + deal_name);
    
    // If estimate exists, link it (even if conversion failed)
    if(!isnull(estimate_id) && estimate_id != "")
    {
        invoice_payload.put("invoiced_estimate_id", estimate_id);
    }
    
    // Create invoice
    create_url = "https://www.zohoapis.com/books/v3/invoices?organization_id=" + org_id;
    create_response = invokeurl
    [
        url: create_url
        type: POST
        parameters: invoice_payload.toString()
        connection: books_conn
    ];
    
    info "Books Invoice Create Response: " + create_response;
    
    if(create_response.get("code") == 0)
    {
        invoice = create_response.get("invoice");
        invoice_id = invoice.get("invoice_id");
        invoice_number = invoice.get("invoice_number");
    }
    else
    {
        error_msg = ifnull(create_response.get("message"), "Unknown error creating invoice");
        return {"status":"error","message":error_msg,"raw_response":create_response};
    }
}

// Mark invoice as "Sent" if mode = "sent"
if(invoice_mode == "sent" && !isnull(invoice_id))
{
    send_url = "https://www.zohoapis.com/books/v3/invoices/" + invoice_id + "/status/sent?organization_id=" + org_id;
    send_response = invokeurl
    [
        url: send_url
        type: POST
        connection: books_conn
    ];
    
    if(send_response.get("code") != 0)
    {
        info "Warning: Failed to mark invoice as sent: " + send_response.get("message");
    }
}

// Update Deal with Invoice ID
update_map = Map();
update_map.put("Books_Invoice_ID__c", invoice_id);
update_deal = zoho.crm.updateRecord("Deals", deal_id, update_map);

info "Invoice created successfully: " + invoice_number;
return {"status":"success","invoice_id":invoice_id,"invoice_number":invoice_number,"mode":invoice_mode};

// -------------------- HELPER FUNCTIONS --------------------
// (Reuse get_books_org_id, ensure_books_contact, extract_deal_line_items from Function 1)