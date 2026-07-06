string standalone.send_mail_merge()
{
	query_map = {
			"send_mail_merge": [
			{
				"mail_merge_template": {
					"name": "Demo_template"
				},
				"from_address": {
					"type": "email",
					"value": "user1@demo10.instawebworks.com.au"
				},
				"to_address": [
					{
						"type": "email",
						"value": "aminalislam4223@gmail.com"
					}
				],
				 "subject": "Hi there",
				 "message": "Big Deal"
			}
		]
	};
	
	
	record = invokeurl
    [
    	url: "https://www.zohoapis.com/crm/v8/Leads/6230848000050672088/actions/send_mail_merge"
    	type: POST
    	body : query_map.toString()
    	connection : "crm_module"
    ];
	info record;
	return "success";
}