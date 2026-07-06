string standalone.get_related_records_rest_api()
{
	record = invokeurl
	[
		url: "https://www.zohoapis.com/crm/v8/Children/6230848000050749005/Notes?fields=Owner,Parent_Id"
		type: GET
		connection:"crm_module"
	];
	info record;
	return "Success";
}