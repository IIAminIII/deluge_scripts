void automation.sending_quote(Int deal_id,String account_name,Int account_id)
{
org_id = 861054558;
quote_map = Map();
deal = zoho.crm.getRecordById("Deals",deal_id);
account = zoho.crm.getRecordById("Accounts",account_id);
if(account.get("Zoho_Book_Customer_ID") == null)
{
	resp = standalone.create_a_book_customer_according_to_account(account_id).toJSONList();
	contact_id = resp.get(0).get("contact").get("contact_id");
}
else
{
	contact_id = account.get("Zoho_Book_Customer_ID");
}
related_items = zoho.crm.getRelatedRecords("Quotes","Deals",deal_id);
crm_quote_id = related_items.get(0).get("id");
line_items = List();
if(related_items.size() > 0)
{
	products = related_items.get(0).get("Product_Details");
	for each  product in products
	{
		product_map = Map();
		quantity = product.get("quantity").toLong();
		product_id = product.get("product").get("id");
		response = zoho.crm.getRecordById("Products",product_id);
		if(response.get("Zoho_Book_Item_ID") == null)
		{
			resp = standalone.create_item_on_book_upon_creating_product(product_id).toJSONList();
			item_id = resp.get(0).get("item").get("item_id");
		}
		else
		{
			item_id = response.get("Zoho_Book_Item_ID");
		}
		product_map = {"item_id":item_id,"quantity":quantity};
		line_items.add(product_map);
	}
}
quote_map.put("customer_id",contact_id);
quote_map.put("line_items",line_items);
resp = zoho.books.createRecord("Estimates",org_id,quote_map,"zoho_books_conn");
book_quote_id = resp.get("estimate").get("estimate_id");
quote = invokeurl
[
	url :"https://www.zohoapis.com/books/v3/estimates/" + book_quote_id + "/status/sent?organization_id=" + org_id + ""
	type :POST
	connection:"zoho_books_conn"
];
info zoho.crm.updateRecord("Quotes",crm_quote_id,{"Quote_Stage":"Sent"});
deal_map = {"Zoho_Book_Quote_ID":book_quote_id,"CRM_Quote_ID":crm_quote_id};
info zoho.crm.updateRecord("Deals",deal_id,deal_map);
}