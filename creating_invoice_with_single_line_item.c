void automation.creating_invoice(Int deal_id,Int account_id)
{
org_id = 861054558;
invoice_map = Map();
line_items = List();
deal = zoho.crm.getRecordById("Deals",deal_id);
account = zoho.crm.getRecordById("Accounts",account_id);
if(account.get("Zoho_Book_Customer_ID") == null)
{
	resp = standalone.create_a_book_customer_according_to_account(account_id);
	if(resp.get("contact_id") != "")
	{
		contact_id = resp.get("contact_id");
	}
}
else
{
	contact_id = account.get("Zoho_Book_Customer_ID");
}
if(deal.get("Zoho_Book_Item_ID") == null){
	product_map = {"name":deal.get("Deal_Name"),"rate":deal.get("Amount"),"description":deal.get("Description")};
	created_product_resp = zoho.books.createRecord("Items",org_id,product_map,"zoho_books_conn");
	item_id = ifNull(created_product_resp.get("item").get("item_id"),"");
	deal_map = {"Zoho_Book_Item_ID":item_id};
	info zoho.crm.updateRecord("Deals",deal_id,deal_map);
}
else {
	item_id = deal.get("Zoho_Book_Item_ID");
}

line_items.add({"item_id":item_id,"quantity":1});

invoice_map.put("customer_id",contact_id);
invoice_map.put("line_items",line_items);
invoice_map.put("tax_id",5556681000002389193);
resp = zoho.books.createRecord("Invoices",org_id,invoice_map,"zoho_books_conn");
book_invoice_id = ifNull(resp.get("invoice").get("invoice_id"),"");
deal_map = {"Zoho_Book_Invoice_ID":book_invoice_id};
info zoho.crm.updateRecord("Deals",deal_id,deal_map);

}