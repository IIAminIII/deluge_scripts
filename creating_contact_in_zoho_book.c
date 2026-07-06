void automation.creating_contact_in_zoho_book(String account_name,Int account_id)
{
org_id = 861054558;
contact_list = list();
contacts = zoho.crm.getRelatedRecords("Contacts","Accounts",account_id);
if(contacts.size() > 0)
{
	for each  contact in contacts
	{
		contact_person_map = {"first_name":contact.get("Last_Name"),"email":contact.get("Email"),"phone":contact.get("Phone")};
		if(contact.get("Primary_Contact") == true)
		{
			contact_person_map.put("is_primary_contact",true);
		}
		contact_list.add(contact_person_map);
	}
}
search_param = {"contact_name":account_name};
response = zoho.books.getRecords("Contacts",org_id,search_param,"zoho_books_conn");
contact_id = response.get("contacts").get(0).get("contact_id");
contact_map = {"contact_persons":contact_list};
zoho.books.updateRecord("Contacts",org_id,contact_id,contact_map,"zoho_books_conn");
}