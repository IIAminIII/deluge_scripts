string standalone.emails_of_a_record()
{
	record = invokeurl
    [
    	url: "https://www.zohoapis.com/crm/v8/Children/6230848000050779068/Emails"
    	type: GET
    	connection : "crm_module"
    ];
	info record;
	return "success";
}