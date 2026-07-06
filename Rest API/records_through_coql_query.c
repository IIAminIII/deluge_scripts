string standalone.records_through_coql_query()
{
	
	query = {
        "select_query" : "select First_Name, Created_Time from Leads where (First_Name is not null and Created_Time >= '2019-02-19T12:57:55+05:30')  group by First_Name, Created_Time order by Created_Time, id asc limit 10"
        };
	resp = invokeurl
    [
    	url: "https://www.zohoapis.com/crm/v8/coql"
    	type: POST
		body : query.toString()
    	connection : "crm_module"
    ];
	info resp;
		
		
	return "success";
}