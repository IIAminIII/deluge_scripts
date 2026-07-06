// ============================================================================
// Function: Record_Books_Payment
// Trigger: Workflow on Deal stage = "PAID"
// Purpose: Records Customer Payment in Zoho Books (marks invoice as Paid)
// ============================================================================

// -------------------- CONFIGURATION --------------------
books_conn = "books_connection";
default_org_id = "";
payment_mode = "cash"; // Options: "cash", "check", "creditcard", "banktransfer", etc.
payment_account_id = ""; // Leave blank to use default, or specify Books account ID

// -------------------- MAIN LOGIC --------------------
deal_id = deal.get("id");
deal_amount = ifnull(deal.get("Amount"), 0);

// Idempotency check
existing_payment_id = deal.get("Books_Payment_ID__c");
if(!isnull(existing_payment_id) && existing_payment_id != "")
{
    info "Payment already recorded: " + existing_payment_id;
    return {"status":"skipped","message":"Payment already recorded","payment_id":existing_payment_id};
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

// Verify invoice exists
invoice_id = deal.get("Books_Invoice_ID__c");
if(isnull(invoice_id) || invoice_id == "")
{
    return {"status":"error","message":"No Books Invoice ID found on Deal. Cannot record payment."};
}

// Get Books contact
books_contact_id = deal.get("Books_Contact_ID__c");
if(isnull(books_contact_id) || books_contact_id == "")
{
    return {"status":"error","message":"No Books Contact ID found on Deal"};
}

// Fetch invoice details to get total amount due
invoice_url = "https://www.zohoapis.com/books/v3/invoices/" + invoice_id + "?organization_id=" + org_id;
invoice_response = invokeurl
[
    url: invoice_url
    type: GET
    connection: books_conn
];

if(invoice_response.get("code") != 0)
{
    return {"status":"error","message":"Failed to fetch invoice details"};
}

invoice_details = invoice_response.get("invoice");
invoice_total = invoice_details.get("total");
invoice_balance = invoice_details.get("balance");

// Determine payment amount (default to full balance)
payment_amount = invoice_balance;
if(payment_amount <= 0)
{
    info "Invoice already fully paid";
    return {"status":"skipped","message":"Invoice already paid"};
}

// Build payment payload
payment_payload = Map();
payment_payload.put("customer_id", books_contact_id);
payment_payload.put("payment_mode", payment_mode);
payment_payload.put("amount", payment_amount);
payment_payload.put("date", zoho.currentdate.toString("yyyy-MM-dd"));
payment_payload.put("reference_number", deal_id);
payment_payload.put("description", "Payment for Deal: " + deal.get("Deal_Name"));

// Link payment to invoice
invoice_payment = Map();
invoice_payment.put("invoice_id", invoice_id);
invoice_payment.put("amount_applied", payment_amount);
payment_payload.put("invoices", [invoice_payment]);

// Optional: Specify payment account
if(!isnull(payment_account_id) && payment_account_id != "")
{
    payment_payload.put("account_id", payment_account_id);
}

// Create customer payment
payment_url = "https://www.zohoapis.com/books/v3/customerpayments?organization_id=" + org_id;
payment_response = invokeurl
[
    url: payment_url
    type: POST
    parameters: payment_payload.toString()
    connection: books_conn
];

info "Books Payment Response: " + payment_response;

// Handle response
if(payment_response.get("code") == 0)
{
    payment = payment_response.get("customerpayment");
    payment_id = payment.get("payment_id");
    payment_number = payment.get("payment_number");
    
    // Update Deal with Payment ID
    update_map = Map();
    update_map.put("Books_Payment_ID__c", payment_id);
    update_deal = zoho.crm.updateRecord("Deals", deal_id, update_map);
    
    info "Payment recorded successfully: " + payment_number;
    return {"status":"success","payment_id":payment_id,"payment_number":payment_number,"amount":payment_amount};
}
else
{
    error_msg = ifnull(payment_response.get("message"), "Unknown error recording payment");
    info "Error recording payment: " + error_msg;
    return {"status":"error","message":error_msg,"raw_response":payment_response};
}

// -------------------- HELPER FUNCTIONS --------------------
// (Reuse get_books_org_id from Function 1)