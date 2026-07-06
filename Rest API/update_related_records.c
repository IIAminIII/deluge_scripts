string standalone.update_related_records()
{
	
	query_map = {
		"data" : [
			{
				"id" : "6230848000050801329"
			}
		]
	};
	
	record = invokeurl
    [
    	url: "https://www.zohoapis.com/crm/v8/Contacts/6230848000049796139/Campaigns"
    	type: PUT
    	body : query_map.toString()
    	connection:"crm_module"
    ];
	info record;
	return "success";
}