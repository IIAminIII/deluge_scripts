string standalone.records_using_external_id_api()
{
	query_map = {
		"data": [
			{
				"Last_Name": "ext contact 1",
				"Account_Name": {
					"id": "6230848000049746278",
					"External_Account_ID": "externalaccount1"
				}
			}
		]
	};
	record = invokeurl
    [
    	url: "https://www.zohoapis.com/crm/v8/Contacts"
    	type: POST
		body : query_map.toString()
    	connection : "crm_module"
    ];
	info record;
	
	return "success";
}