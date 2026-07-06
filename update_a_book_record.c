void automation.update_books_record()
{
org_id = 861054558;
contact = zoho.books.getRecordsByID("Contacts",org_id,5556681000002184094,"zoho_books_conn");
update_map = {"contact_name":"Quick Traders INC.","company_name":"Quick Traders INC.","contact_persons":{{"phone":"01823934526"}}};
zoho.books.updateRecord("Contacts",org_id,5556681000002184094,update_map,"zoho_books_conn");
}