void automation.get_records_from_books()
{
    org_id = 861054558;
    search_param = {"contact_name" : "Quick Traders INC."};
    info zoho.books.getRecords("Contacts", org_id, search_param, "zoho_books_conn");
}