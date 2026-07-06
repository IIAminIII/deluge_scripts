void automation.test_desk(Int deal_id)
{
deapartment_id = 1089745000000006907;
org_id = 878834870;
deal = zoho.crm.getRecordById("Deals",deal_id);
deal_name = ifnull(deal.get("Deal_Name"),"");
email = ifnull(deal.get("Email"),"");
contact_id = ifnull(ifnull(deal.get("Contact_Name"),Map()).get("id"),"");
account_id = ifnull(ifnull(deal.get("Account_Name"),Map()).get("id"),"");
if(account_id != "")
{
	account = zoho.crm.getRecordById("Accounts",account_id);
	zoho_desk_account_id = ifnull(account.get("Zoho_Desk_Account_ID"),"");
	if(zoho_desk_account_id == "")
	{
		account_map = {"accountName":ifnull(account.get("Account_Name"),""),"phone":ifnull(account.get("Phone"),""),"email":ifnull(account.get("Acc_Email"),"")};
		account_response = ifnull(zoho.desk.create(org_id,"accounts",account_map,"desk_conn"),Map());
		zoho_desk_account_id = ifnull(account_response.get("id"),"");
		zoho.crm.updateRecord("Accounts", account_id, {"Zoho_Desk_Account_ID":zoho_desk_account_id});
	}
}
if(contact_id != "")
{ 
	contact = zoho.crm.getRecordById("Contacts",contact_id); 
	zoho_desk_contact_id = ifnull(contact.get("Zoho_Desk_Contact_ID"),"");
	if(zoho_desk_contact_id == "")
	{
		contact_map = {"lastName" : ifnull(contact.get("Last_Name"),""),"email" : ifnull(contact.get("Email"),""),"phone" : ifnull(contact.get("Phone"),"")};
		contact_response = ifnull(zoho.desk.create(org_id,"contacts",contact_map,"desk_conn"),Map());
		zoho_desk_contact_id = ifnull(contact_response.get("id"),"");
		zoho.crm.updateRecord("Contacts", contact_id, {"Zoho_Desk_Contact_ID":zoho_desk_contact_id});
	}
}
record_value = {"subject":deal_name,"email":email,"departmentId":deapartment_id,"contactId":zoho_desk_contact_id,"accountId" :zoho_desk_account_id};
info zoho.desk.create(org_id, "tickets", record_value, "desk_conn"); 
}