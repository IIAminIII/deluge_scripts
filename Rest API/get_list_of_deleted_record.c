string standalone.get_list_of_deleted_record()
{
	record = invokeurl
    [
    	url: "https://www.zohoapis.com/crm/v8/Children/deleted?type=all"
    	type: GET
    	connection : "crm_module"
    ];
	info record;
	return "success";
}