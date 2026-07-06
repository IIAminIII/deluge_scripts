void automation.update_primary_billing_and_shipping_address()
{
header_map = {"Content-Type":"application/json","accept":"application/json","Authorization":"Bearer eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJOYW1lIjoiWm9obyBDUk0iLCJSZXZvY2F0aW9uSWQiOiI0YjhiM2E1Mi1lMjc1LTRkM2EtYTE5YS0wOGM2YmI0MGJjNDUiLCJleHAiOjI4NDAwMzI4MDAsImlzcyI6Im1hcmlldHRhc2hlZXRtZXRhbC5mdWxjcnVtcHJvLmNvbSIsImF1ZCI6Im1hcmlldHRhc2hlZXRtZXRhbCJ9.mIGfN_7meAkT76LvbWbYzISf6Oh8uuuZIUV7LxJv9ks"};
address_id = "6989197000002420029";
address = zoho.crm.getRecordById("Customer_Addresses",address_id);
primary_billing = ifnull(address.get("Primary_Billing"),false);
primary_shipping = ifnull(address.get("Primary_Shipping"),false);
info {"primary_billing" : primary_billing};
info {"primary_shipping": primary_shipping};
primary_fulcrum_address_id = ifnull(address.get("Address_ID"),"");
account_id = ifnull(ifnull(address.get("Account_Name"),Map()).get("id"),"");
account = zoho.crm.getRecordById("Accounts",account_id);
fulcrum_customer_id = ifnull(account.get("Fulcrum_ID"),"");
related_addresses = zoho.crm.getRelatedRecords("Customer_Addresses","Accounts",account_id);
if(related_addresses.size() > 0)
{
	for each  address in related_addresses
	{
		id = ifnull(address.get("id"),"");
		address_map = Map();
		if(address_id != id)
		{
			if(primary_billing)
			{
				address_map.put("Primary_Billing",false);
			}
			if(primary_shipping)
			{
				address_map.put("Primary_Shipping",false);
			}
		}
		zoho.crm.updateRecord("Customer_Addresses",id,address_map);
		fulcrum_address_id = ifnull(address.get("Address_ID"),"");
		if(address.get("Address1") != null && address.get("City") != null && address.get("Postal_Code") != null)
		{
			fulcrum_address_map = {
				"address1":ifnull(address.get("Address1"),""),
				"postalCode":ifnull(address.get("Postal_Code"),""),
				"city":ifnull(address.get("City"),""),
				"name":ifnull(address.get("Name"),""),
				"phone":ifnull(address.get("Phone"),""),
				"country":ifnull(address.get("Country"),""),
				"stateProvince":ifnull(address.get("State_Province"),""),
				"notes":ifnull(address.get("Note"),""),
				"primaryBilling":ifnull(address.get("Primary_Billing"),false),
				"primaryShipping":ifnull(address.get("Primary_Shipping"),false)
			};
			if(fulcrum_address_id != "" &&  fulcrum_customer_id != "")
			{
				update_address_resp = invokeurl
				[
					url :"https://api.fulcrumpro.com/api/customers/" + fulcrum_customer_id + "/addresses/" + fulcrum_address_id
					type :PUT
					parameters:fulcrum_address_map.toString()
					headers:header_map
				];
				info update_address_resp;
			}
		}
	}
}
account_address_map = Map();
if(primary_billing)
{
	account_address_map.put("Billing_Street",ifnull(address.get("Address1"),""));
	account_address_map.put("Billing_State",ifnull(address.get("State_Province"),""));
	account_address_map.put("Billing_Code",ifnull(address.get("Postal_Code"),""));
	account_address_map.put("Billing_City",ifnull(address.get("City"),""));
	account_address_map.put("Billing_Country",ifnull(address.get("Country"),""));
}
if(primary_shipping)
{
	account_address_map.put("Shipping_Street",ifnull(address.get("Address1"),""));
	account_address_map.put("Shipping_State",ifnull(address.get("State_Province"),""));
	account_address_map.put("Shipping_Code",ifnull(address.get("Postal_Code"),""));
	account_address_map.put("Shipping_City",ifnull(address.get("City"),""));
	account_address_map.put("Shipping_Country",ifnull(address.get("Country"),""));
}
zoho.crm.updateRecord("Accounts",account_id,account_address_map);

}