string standalone.get_related_records_count_of_a_record()
{
	query_map = {
				{
				"get_related_records_count": [
					{
						"related_list": {
							"api_name": "Notes"
						}
					}
			]
		}
	};
	
	record = invokeurl
	[
		url: "https://www.zohoapis.com/crm/v8/Children/6230848000050749005/actions/get_related_records_count"
		type: POST
		body : query_map.toString()
		connection:"crm_module"
	];
	info record;
	return "Success";
}