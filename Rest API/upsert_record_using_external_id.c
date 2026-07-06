string standalone.upsert_record_using_external_id()
{	
	query_map = {
		"data": [
			{
				"Last_Name": "Boyle",
				"External_ID": "Boyle1",
				"Email": "p.boyle@abc.com"
			}
		]
	};
	record = invokeurl
    [
    	url: "https://www.zohoapis.com/crm/v8/Contacts/upsert"
    	type: POST
    	body : query_map.toString()
    	connection : "crm_module" 
    ];
	info record;
	return "success";
}