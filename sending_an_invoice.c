void automation.send_an_invoice(Int deal_id,Int account_id)
{
org_id = 861054558;
book_invoice_map = Map();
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
related_items = zoho.crm.getRelatedRecords("Invoices","Deals",deal_id);
crm_invoice_id = related_items.get(0).get("id");
line_items = List();
if(related_items.size() > 0)
{
	products = related_items.get(0).get("Product_Details");
	total_items_price = 0;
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
		total_items_price = total_items_price + product.get("total");
	}
}
info crm_invoice_id;
crm_invoice_map = Map();
if(deal.get("Discount") == true)
{
	discount_amount = related_items.get(0).get("Discount");
	if(related_items.get(0).get("Discount") == 0)
	{
		discount_amount = (total_items_price * 10) / 100;
	}
	crm_invoice_map.put("Discount",discount_amount);
	total_after_discount = total_items_price - discount_amount;
	book_invoice_map.put("discount_type","entity_level");
	book_invoice_map.put("is_discount_before_tax",true);
	book_invoice_map.put("discount",discount_amount);
}
book_invoice_map.put("customer_id",contact_id);
book_invoice_map.put("line_items",line_items);
resp = zoho.books.createRecord("Invoices",org_id,book_invoice_map,"zoho_books_conn");
book_invoice_id = resp.get("invoice").get("invoice_id");
invoice = invokeurl
[
	url :"https://www.zohoapis.com/books/v3/invoices/" + book_invoice_id + "/status/sent?organization_id=" + org_id
	type :POST
	connection:"zoho_books_conn"
];
crm_invoice_map.put("Status","Sent");
info zoho.crm.updateRecord("Invoices",crm_invoice_id,crm_invoice_map);
deal_map = {"Zoho_Book_Invoice_ID":book_invoice_id,"CRM_Invoice_ID":crm_invoice_id};
zoho.crm.updateRecord("Deals",deal_id,deal_map);
}