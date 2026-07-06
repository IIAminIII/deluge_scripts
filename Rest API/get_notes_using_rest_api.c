string standalone.get_note_from_module_using_rest()
{
	record = invokeurl
	[
		url: "https://www.zohoapis.com/crm/v8/Notes?fields=Owner,Created_Time,Note_Title"
		type: GET
		connection:"crm_module"
	];
	info record;
	return "success";
}   