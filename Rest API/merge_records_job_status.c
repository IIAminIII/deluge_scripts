string standalone.merge_records_job_status()
{
	record = invokeurl
    [
    	url: "https://www.zohoapis.com/crm/v8/Leads/6230848000050672088/actions/merge"
    	type: GET
    	connection : "crm_module"
    ];
	info record;
	return "success";
}