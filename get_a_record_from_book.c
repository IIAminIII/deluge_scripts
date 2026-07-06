void automation.get_a_record_from_book()
{
	org_id = 861054558;
	response = zoho.books.getRecordsById("Contacts",org_id,"5556681000002184186", "zoho_books_conn");
	info response;
}