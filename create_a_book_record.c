void automation.create_books_record()
{
org_id = 861054558;
contacts = zoho.crm.getRecords("Contacts",1,10);
contact_list = List();
for each  contact in contacts
{
	contact_map = {"contact_name":contact.get("Full_Name"),"company_name":contact.get("Full_Name"),"billing_address":{"phone":contact.get("Phone")}};
	zoho.books.createRecord("Contacts",org_id,contact_map,"zoho_books_conn");
}
}