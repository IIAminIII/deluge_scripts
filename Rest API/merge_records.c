string standalone.merge_records()
{
	query_map = {
			"merge": [
				{
					"data": [
						{
							"id": "6230848000050670087",
							"_fields": [
								{
									"api_name": "Annual_Revenue"
								},
								{
									"api_name": "Last_Name"
								}
							]
						}
					]
				}
			]
		};
	
	
	record = invokeurl
    [
    	url: "https://www.zohoapis.com/crm/v8/Leads/6230848000050672088/actions/merge"
    	type: POST
    	body : query_map.toString()
    	connection : "crm_module"
    ];
	info record;
	return "success";
}