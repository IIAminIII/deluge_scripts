string standalone.update_record_using_external_id()
{
	query_map =
	{
		"data": [
			{
				"id": "6230848000050982001",
				"External_ID": "extcontact1",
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
    	type: PUT
		body : query_map.toString()
    	connection: "crm_module" 
    ];
	info record;
	return "success";
}