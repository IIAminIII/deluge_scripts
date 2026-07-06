string standalone.associate_email_with_a_record1()
{
	query_map = {
  "Emails": [
    {
      "from": {
        "user_name": "Admin",
        "email": "user1@demo10.instawebworks.com.au"
      },
      "to": [
        {
          "user_name": "kev",
          "email": "aminalislam4223@gmail.com"
        }
      ],
   "subject": "Other User email",
      "content": "<h3><span style=\"background-color: rgb(254, 255, 102)\">Mail is of rich text format</span></h3><h3><span style=\"background-color: rgb(254, 255, 102)\">REGARDS,</span></h3><div><span style=\"background-color: rgb(254, 255, 102)\">AZ</span></div><div><span style=\"background-color: rgb(254, 255, 102)\">ADMIN</span></div> <div></div>",
      "mail_format": "html",
      "date_time": "2018-06-12T12:12:12+05:30",
      "sent": false,
      "original_message_id": "1234534dead-asds3322w243"
    }
  ]
};
	
	
	resp = invokeurl
    [
    	url: "https://www.zohoapis.com/crm/v8/Children/6230848000050779073/actions/associate_email"
    	type: POST
    	body : query_map.toString()
    	connection : "crm_module"
    ];
	info resp;
	return "success";
}