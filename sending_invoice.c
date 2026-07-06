void automation.sending_invoice(Int deal_id,String book_quote_id,String crm_quote_id)
{
org_id = 861054558;
estimate = zoho.books.getRecordsByID("Estimates",org_id,book_quote_id,"zoho_books_conn");
items = estimate.get("estimate").get("line_items");
line_items = list();
for each  item in items
{
	product_map = {"item_id":item.get("item_id"),"quantity":item.get("quantity").toLong()};
	line_items.add(product_map);
}
invoice_map = Map();
invoice_map.put("customer_id",estimate.get("estimate").get("customer_id"));
invoice_map.put("line_items",line_items);
resp = zoho.books.createRecord("Invoices",org_id,invoice_map,"zoho_books_conn");
book_invoice_id = resp.get("invoice").get("invoice_id");

invoice = invokeUrl
[
url: "https://www.zohoapis.com/books/v3/invoices/"+book_invoice_id+"/status/sent?organization_id="+org_id
type: POST
connection: "zoho_books_conn"
];

crm_invoice_id = standalone.creating_invoice_in_crm(crm_quote_id);

zoho.crm.updateRecord("Invoices", crm_invoice_id.toLong(), {"Status" : "Sent"});
update_map = {"Zoho_Book_Invoice_ID":book_invoice_id,"CRM_Invoice_ID" : crm_invoice_id};
zoho.crm.updateRecord("Deals",deal_id,update_map);
}