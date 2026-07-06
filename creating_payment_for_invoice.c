void automation.creating_payment_for_invoice(String book_invoice_id,String crm_invoice_id)
{
book_invoice_id = book_invoice_id.toLong();
org_id = 861054558;
resp = zoho.books.getRecordsByID("Invoices",org_id,book_invoice_id,"zoho_books_conn");
payment_map = {"invoice_id":book_invoice_id,"amount_applied":resp.get("invoice").get("total").toLong(),"amount":resp.get("invoice").get("total").toLong(),"customer_id":resp.get("invoice").get("customer_id"),"payment_mode":"cash","invoices":{{"invoice_id":book_invoice_id,"amount_applied":resp.get("invoice").get("total").toLong()}}};
response = invokeurl
[
	url :"https://www.zohoapis.com/books/v3/customerpayments?organization_id" + org_id
	type :POST
	body:payment_map.toString()
	connection:"zoho_books_conn"
];
crm_invoice_id = crm_invoice_id.toLong();
zoho.crm.updateRecord("Invoices", crm_invoice_id, {"Status" : "Paid"});
}   