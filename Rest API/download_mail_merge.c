string standalone.download_mail_merge()
{
	query_map = {
		{
		  "download_mail_merge": [
			{
			  "mail_merge_template": {
				"name": "Demo_template"
			  },
			  "output_format": "pdf"
			}
		  ]
		}		
	};
	
	record = invokeurl
    [
    	url: "https://www.zohoapis.com/crm/v8/Leads/6230848000050672088/actions/download_mail_merge"
    	type: POST
    	body : query_map.toString()
    	connection : "crm_module"
    ];
	info record;
	return "success";
}