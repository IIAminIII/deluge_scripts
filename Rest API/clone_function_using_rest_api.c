string standalone.clone_function_using_rest_api()
{
	
	record = invokeurl
    [
    	url: "https://www.zohoapis.com/crm/v8/Children/6230848000050733007/actions/clone"
    	type: POST
    	connection : "crm_module"
    ];
	return "success";
}