void automation.making_primary_contact_v2(Int contact_id)
{
contact_info = zoho.crm.getRecordById("Contacts",contact_id);
account_name = contact_info.get("Account_Name");
is_primary_contact = contact_info.get("Primary_Contact");
if(account_name != null)
{
	account_id = account_name.get("id");
	related_contacts = zoho.crm.getRelatedRecords("Contacts","Accounts",account_id);
	if(related_contacts.size() == 1)
	{
		contact_map = {"Primary_Contact":true};
		zoho.crm.updateRecord("Contacts",contact_id,contact_map);
	}
	else
	{
		update_contact = List();
		for each  contact in related_contacts
		{
			id = contact.get("id");
			primary_check = contact.get("Primary_Contact");
			if(contact_id == id)
			{
				contact_map = {"id":id,"Primary_Contact":is_primary_contact};
			}
			else
			{
				if(is_primary_contact)
				{
					contact_map = {"id":id,"Primary_Contact":false};
				}
				else
				{
					contact_map = {"id":id,"Primary_Contact":primary_check};
				}
			}
			update_contact.add(contact_map);
			if(update_contact.size() == 100)
			{
				zoho.crm.bulkUpdate("Contacts",update_contact);
				update_contact = List();
			}
		}
		if(update_contact.size() > 0)
		{
			zoho.crm.bulkUpdate("Contacts",update_contact);
			update_contact = List();
		}
	}
}
}