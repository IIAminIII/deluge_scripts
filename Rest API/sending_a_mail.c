string standalone.sending_a_mail()
{
	query_map = {
		"data" : [	
			{
				"from": {
                "user_name": "Admin",
                "email": "user1@demo10.instawebworks.com.au"
				},
				"to": [
					{
						"user_name": "kevin",
						"email": "whtdahellizdis@gmail.com"
					}
				],
				
			"scheduled_time": "2025-09-12T10:19:12+06:00",
            "subject": "Testing Send Mail API",
            "content": "this is test email",
            "mail_format": "text"
			}
		]
	};
	
	record = invokeurl
    [
    	url: "https://www.zohoapis.com/crm/v8/Children/6230848000050779073/actions/send_mail"
    	type: POST
    	body : query_map.toString()
		connection : "crm_module"
    ];
	info record;
	return "success";
}