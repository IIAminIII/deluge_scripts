void automation.update_primary_billing_and_shipping_address()
{
header_map = {"Content-Type":"application/json","accept":"application/json","Authorization":"Bearer eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJOYW1lIjoiWm9obyBDUk0iLCJSZXZvY2F0aW9uSWQiOiI0YjhiM2E1Mi1lMjc1LTRkM2EtYTE5YS0wOGM2YmI0MGJjNDUiLCJleHAiOjI4NDAwMzI4MDAsImlzcyI6Im1hcmlldHRhc2hlZXRtZXRhbC5mdWxjcnVtcHJvLmNvbSIsImF1ZCI6Im1hcmlldHRhc2hlZXRtZXRhbCJ9.mIGfN_7meAkT76LvbWbYzISf6Oh8uuuZIUV7LxJv9ks"};
address_id = "6989197000004641016";
address = zoho.crm.getRecordById("Customer_Addresses",address_id);
primary_billing = ifnull(address.get("Primary_Billing"),false);
primary_shipping = ifnull(address.get("Primary_Shipping"),false);
address1 = ifnull(address.get("Address1"),"");
state = ifnull(address.get("State_Province"),"");
postal_code = ifnull(address.get("Postal_Code"),"");
city = ifnull(address.get("City"),"");
country = ifnull(address.get("Country"),"");
primary_fulcrum_address_id = ifnull(address.get("Address_ID"),"");
account_id = ifnull(ifnull(address.get("Account_Name"),Map()).get("id"),"");
account = zoho.crm.getRecordById("Accounts",account_id);
fulcrum_customer_id = ifnull(account.get("Fulcrum_ID"),"");
related_addresses = zoho.crm.getRelatedRecords("Customer_Addresses","Accounts",account_id);
update_address = List();
if(related_addresses.size() > 0)
{
	for each  address in related_addresses
	{
		id = ifnull(address.get("id"),"");
		address_map = Map();
		if(address_id != id)
		{
			address_map.put("id",id);
			if(primary_billing)
			{
				address_map.put("Primary_Billing",false);
			}
			if(primary_shipping)
			{
				address_map.put("Primary_Shipping",false);
			}
		}
		update_address.add(address_map);
	}
}
if(update_address.size() > 0)
{
	zoho.crm.bulkUpdate("Customer_Addresses",update_address);
}
account_address_map = Map();
if(primary_billing)
{
	account_address_map.put("Billing_Street",address1);
	account_address_map.put("Billing_State",state);
	account_address_map.put("Billing_Code",postal_code);
	account_address_map.put("Billing_City",city);
	account_address_map.put("Billing_Country",country);
}
if(primary_shipping)
{
	account_address_map.put("Shipping_Street",address1);
	account_address_map.put("Shipping_State",state);
	account_address_map.put("Shipping_Code",postal_code);
	account_address_map.put("Shipping_City",city);
	account_address_map.put("Shipping_Country",country);
}
zoho.crm.updateRecord("Accounts",account_id,account_address_map);
if(fulcrum_customer_id != "")
{
	fulcrum_address_list = invokeurl
	[
		url :"https://api.fulcrumpro.com/api/customers/" + fulcrum_customer_id + "/addresses/list"
		type :POST
		headers:header_map
	];
	info fulcrum_address_list;
	if(fulcrum_address_list.size() > 0)
	{
		for each  address in fulcrum_address_list
		{
			fulcrum_address_id = ifnull(address.get("id"),"");
			if(fulcrum_address_id != "")
			{
				fulcrum_address_map = Map();
				if(address1 != "" && city != "" && postal_code != "")
				{
					fulcrum_address_map = {"address1":address1,"postalCode":postal_code,"city":city};
					if(primary_fulcrum_address_id == fulcrum_address_id)
					{
						if(primary_billing)
						{
							fulcrum_address_map.put("primaryBilling",true);
						}
						if(primary_shipping)
						{
							fulcrum_address_map.put("primaryShipping",true);
						}
					}
					else
					{
						if(primary_billing)
						{
							fulcrum_address_map.put("primaryBilling",false);
						}
						if(primary_shipping)
						{
							fulcrum_address_map.put("primaryShipping",false);
						}
					}
				}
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
}