string standalone.fulcrum_to_crm_quote_sync()
{
key = "Fetch_Quotes_Fulcrumpro";
set_value = null;
if(set_value != null)
{
	page_no = ifnull(getUrl("https://api.easy-pluginz.com/admin/v2/utils/getincrementalvalue?key=" + key + "&value=" + set_value).get("data"),"0").toLong();
}
else
{
	page_no = ifnull(getUrl("https://api.easy-pluginz.com/admin/v2/utils/getincrementalvalue?key=" + key).get("data"),"0").toLong();
}
info page_no;
quote_id = "6924a77e543efe018b5e416e";
header_map = {"Content-Type":"application/json","accept":"application/json","Authorization":"Bearer eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJOYW1lIjoiWm9obyBDUk0iLCJSZXZvY2F0aW9uSWQiOiI0YjhiM2E1Mi1lMjc1LTRkM2EtYTE5YS0wOGM2YmI0MGJjNDUiLCJleHAiOjI4NDAwMzI4MDAsImlzcyI6Im1hcmlldHRhc2hlZXRtZXRhbC5mdWxjcnVtcHJvLmNvbSIsImF1ZCI6Im1hcmlldHRhc2hlZXRtZXRhbCJ9.mIGfN_7meAkT76LvbWbYzISf6Oh8uuuZIUV7LxJv9ks"};
params = Map();
quotes = invokeurl
[
	url :"https://api.fulcrumpro.com/api/quotes/list?take=5"
	type :POST
	parameters:params.toString()
	headers:header_map
];
info quotes;
create_quote_list = List();
for each  quote in quotes
{
	fulcrum_quote_id = ifnull(quote.get("id"),"");
	line_itmes = invokeurl
	[
		url :"https://api.fulcrumpro.com/api/quotes/" + fulcrum_quote_id + "/part-line-items/list"
		type :POST
		parameters:params.toString()
		headers:header_map
	];
	product_list = List();
	item_id_string = "";
	for each  item in line_itmes
	{
		item_id = ifnull(item.get("itemId"),0);
		queryMap = Map();
		queryMap.put("select_query","select Fulcrum_Id from Products where Fulcrum_Id in ('" + item_id + "')");
		response = invokeurl
		[
			url :"https://www.zohoapis.com/crm/v8/coql"
			type :POST
			parameters:queryMap.toString()
			connection:"seam_crm_conn"
		];
		item_id = ifnull(ifnull(response.get("data"),list()).get(0).get("id"),"");
		product_map = {"product":{"id":item_id},"quantity":ifnull(item.get("quantity"),0),"Discount":ifnull(item.get("discountAmount"),0),"total_after_discount":ifnull(item.get("quantity"),0),"net_total":ifnull(item.get("preDiscountSubTotal"),0),"book":null,"Tax":0,"list_price":ifnull(item.get("price"),0),"unit_price":ifnull(item.get("price"),0),"total":ifnull(item.get("subTotal"),0),"Line_Item_ID":item_id,"product_description":ifnull(item.get("description"),0),"line_tax":{}};
		product_list.add(product_map);
	}
	fulcrum_customer_id = ifnull(quote.get("customerId"),"");
	account_id = ifnull(ifnull(zoho.crm.searchRecords("Accounts","(Fulcrum_ID:equals:" + fulcrum_customer_id + ")"),list()).get(0).get("id"),"");
	if(quote.get("quotedDate") != null)
	{
		quoted_date = quote.get("quotedDate").toString("yyyy-MM-dd HH:mm:ss").replaceAll(" ","T");
	}
	quote_map = {"Subject":fulcrum_quote_id,"Account_Name":{"id":account_id},"Fulcrum_Quote_ID":fulcrum_quote_id,"Fulcrum_Customer_ID":fulcrum_customer_id,"Fulcrum_Number":ifnull(quote.get("number"),"") + "","Quoted_Date":quoted_date,"Status":ifnull(quote.get("status"),""),"Currency_ID":ifnull(ifnull(quote.get("currencyInfo"),Map()).get("id"),""),"Document_Currency_Code":ifnull(ifnull(quote.get("currencyInfo"),Map()).get("documentCurrencyCode"),""),"Total_In_Primary_Currency":ifnull(quote.get("totalInPrimaryCurrency").toString(),""),"Primary_Currency_Code":ifnull(ifnull(quote.get("currencyInfo"),Map()).get("primaryCurrencyCode"),""),"Exchange_Rate":ifnull(ifnull(quote.get("currencyInfo"),Map()).get("exchangeRate"),0),"Exchange_Rate_Error":ifnull(ifnull(quote.get("currencyInfo"),Map()).get("exchangeRateError"),""),"Opportunity":ifnull(quote.get("opportunity"),""),"Sales_Person_Id":ifnull(quote.get("salesPersonId"),""),"Billing_Name":ifnull(ifnull(quote.get("billingAddress"),Map()).get("name"),""),"Billing_Address1":ifnull(ifnull(quote.get("billingAddress"),Map()).get("address1"),""),"Billing_Address2":ifnull(ifnull(quote.get("billingAddress"),Map()).get("address2"),""),"Billing_Address3":ifnull(ifnull(quote.get("billingAddress"),Map()).get("address3"),""),"Billing_City":ifnull(ifnull(quote.get("billingAddress"),Map()).get("city"),""),"Billing_State_Province":ifnull(ifnull(quote.get("billingAddress"),Map()).get("stateProvince"),""),"Billing_Postal_Code":ifnull(ifnull(quote.get("billingAddress"),Map()).get("postalCode"),""),"Billing_Country":ifnull(ifnull(quote.get("billingAddress"),Map()).get("country"),""),"Billing_Phone":ifnull(ifnull(quote.get("billingAddress"),Map()).get("phone"),""),"Billing_Email":ifnull(ifnull(quote.get("billingAddress"),Map()).get("email"),""),"Shipping_Name":ifnull(ifnull(quote.get("shippingAddresses"),{Map()}).get(0).get("name"),""),"Shipping_Address1":ifnull(ifnull(quote.get("shippingAddresses"),{Map()}).get(0).get("address1"),""),"Shipping_Address2":ifnull(ifnull(quote.get("shippingAddresses"),{Map()}).get(0).get("address1"),""),"Shipping_Address3":ifnull(ifnull(quote.get("shippingAddresses"),{Map()}).get(0).get("address1"),""),"Shipping_City":ifnull(ifnull(quote.get("shippingAddresses"),{Map()}).get(0).get("city"),""),"Shipping_State_Province":ifnull(ifnull(quote.get("shippingAddresses"),{Map()}).get(0).get("stateProvince"),""),"Shipping_Postal_Code":ifnull(ifnull(quote.get("shippingAddresses"),{Map()}).get(0).get("postalCode"),""),"Shipping_Country":ifnull(ifnull(quote.get("shippingAddresses"),{Map()}).get(0).get("country"),""),"Shipping_Phone":ifnull(ifnull(quote.get("shippingAddresses"),{Map()}).get(0).get("phone"),""),"Shipping_Email":ifnull(ifnull(quote.get("shippingAddresses"),{Map()}).get(0).get("email"),""),"Company_Id":ifnull(quote.get("companyId"),""),"Payment_Terms_Id":ifnull(quote.get("paymentTermsId"),""),"Payment_Terms_Name":ifnull(ifnull(quote.get("paymentTerms"),Map()).get("name"),""),"Notes_To_Customer":ifnull(quote.get("notesToCustomer"),""),"Product_Details":product_list};
	create_quote_list.add(quote_map);
	if(create_quote_list.size() == 100)
	{
		info zoho.crm.bulkCreate("Quotes",create_quote_list);
		create_quote_list = list();
	}
}
if(create_quote_list.size() > 0)
{
	info zoho.crm.bulkCreate("Quotes",create_quote_list);
}
return "success";
}