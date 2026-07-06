void automation.converted_lead_into_account_contact_deal(int Lead_Id)
{
lead = zoho.crm.getRecordById("Leads",Lead_Id);
deal_map = Map();
contact_map = Map();
account_map = {"Account_Name":lead.get("Company"),"Acc_Email":lead.get("Email"),"Description":lead.get("Description"),"Phone":lead.get("Phone"),"Billing_City":lead.get("City"),"Billing_Country":lead.get("Country"),"Billing_State":lead.get("State"),"Billing_Street":lead.get("Street"),"Annual_Revenue":lead.get("Annual_Revenue")};
name = ifNull(lead.get("Company"),"");
account_resp = zoho.crm.searchRecords("Accounts","(Account_Name:equals:" + name + ")");
info account_resp.size();
if(account_resp.size() > 0)
{
	deal_map.put("Account_Name",{"id":ifNull(account_resp.get(0).get("id"),"")});
	contact_map.put("Account_Name",{"id":ifNull(account_resp.get(0).get("id"),"")});
}
else
{
	created_account_resp = zoho.crm.createRecord("Accounts",account_map);
	deal_map.put("Account_Name",{"id":ifNull(created_account_resp.get("id"),"")});
	contact_map.put("Account_Name",{"id":ifNull(created_account_resp.get("id"),"")});
}
email = ifNull(lead.get("Email"),"");
info lead.get("Email");
contact_resp = zoho.crm.searchRecords("Contacts","(Email:equals:" + email + ")");
info contact_resp.size();
	if(contact_resp.size() > 0)
	{
		deal_map.put("Contact_Name",{"id":ifNull(contact_resp.get(0).get("id"),"")});
	}
	else
	{	
		contact_map_updated = {"Last_Name":lead.get("Last_Name"),"Phone":lead.get("Phone"),"Email":lead.get("Email"),"Description":lead.get("Description"),"Lead_Source":lead.get("Lead_Source"),"Account_Name":{"id":created_account_resp.get("id"),"Mailing_City":lead.get("City"),"Mailing_Country":lead.get("Country"),"Mailing_State":lead.get("State"),"Mailing_Street":lead.get("Street"),"Title":lead.get("Title")}};
		contact_map.putAll(contact_map_updated);
		created_contact_resp = zoho.crm.createRecord("Contacts",contact_map);
		deal_map.put("Contact_Name",{"id" : ifNull(created_contact.resp.get("id")),""});
	}
deal_map_updated = {"Deal_Name":lead.get("Last_Name"),"Description":lead.get("Description"),"Lead_Source":lead.get("Lead_Source"),"Pipeline":"Pipeline","Stage":"Qualification"};
deal_map.putAll(deal_map_updated);
deal_resp = zoho.crm.createRecord("Deals",deal_map);
deal_id = deal_resp.get("id");
delete_lead = Map();
delete_lead.put("module","Leads");
delete_lead.put("id",Lead_Id);
delete_rsp = zoho.crm.invokeConnector("crm.delete",delete_lead);
}