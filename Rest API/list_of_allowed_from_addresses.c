string standalone.list_of_allowed_from_addresses()
{
	record = invokeurl
    [
    	url: "https://www.zohoapis.com/crm/v8/settings/emails/actions/from_addresses"
    	type: GET
    	connection : "crm_module"
    ];
	info record;
	return "success";
}