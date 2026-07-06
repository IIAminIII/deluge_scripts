void automation.converting_quote_or_invoices_based_on_deal_stage(Int deal_id,String account_name)
{
	org_id = 861054558;
	deal = zoho.crm.getRecordById("Deals",deal_id);
	account_name = {"contact_name":account_name};
	customer = zoho.books.getRecords("Contacts",org_id,account_name,"zoho_books_conn");
	quote_map = Map();
	contact_id = "";
	if(customer.get("contacts").size() > 0)
	{
		contact_id = customer.get("contacts").get(0).get("contact_id");
		quote_map.put("customer_id",contact_id);
	}
	else
	{
		contact_map = {"contact_name":deal.get("Account_Name"),"company_name":deal.get("Account_Name")};
		resp = zoho.books.createRecord("Contacts",org_id,contact_map,"zoho_books_conn");
		contact_id = resp.get("contact").get("contact_id");
		quote_map.put("customer_id",contact_id);
	}
	related_items = zoho.crm.getRelatedRecords("Quotes","Deals",deal_id);
	line_items = List();
	if(related_items.size() > 0){
		products = related_items.get(0).get("Product_Details");
		for each product in products
		{
			product_map = Map();
			quantity = product.get("quantity").toLong();
			search_param = {"name": product.get("product").get("name")}; 
			response = zoho.books.getRecords("Items",org_id, search_param, "zoho_books_conn");
			item_id = response.get("items").get(0).get("item_id");
			
			product_map = {
				"item_id":item_id,
				"quantity" : quantity
			};	
			line_items.add(product_map);	
		}
	}
	quote_map.put("line_items", line_items);
	info zoho.books.createRecord("Estimates", org_id, quote_map,"zoho_books_conn");
}