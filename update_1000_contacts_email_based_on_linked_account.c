string standalone.update_1000_contacts_email_based_on_linked_account()
{
n = 5;
counter = ".".leftPad(n).toList("");
accounts = Map();
update_contact_list = List();
for each index i in counter
{
	account_list = zoho.crm.getRecords("Accounts",i + 1,200);
	for each  account in account_list
	{	
		accounts.put(account.get("id") + "",account.get("Acc_Email"));
	}

}
for each index i in counter
{
	contact_list = zoho.crm.getRecords("Contacts",i + 1,200);
	for each  contact in contact_list
	{
		account_name = contact.get("Account_Name");
		contact_id = contact.get("id");
		if(account_name != null)
		{
			account_id = account_name.get("id");
			email = accounts.get(account_id);
			contact_map = {"id":contact_id,"Email":email};
			update_contact_list.add(contact_map);
			if(update_contact_list.size() == 100)
			{
				zoho.crm.bulkUpdate("Contacts",update_contact_list);
				update_contact_list = List();
			}		
		}
	}	
}
if(update_contact_list.size() > 0)
{
	zoho.crm.bulkUpdate("Contacts",update_contact_list);
	update_contact_list = List();
}
return {"message":"success"};
}