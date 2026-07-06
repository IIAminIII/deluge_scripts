string standalone.delink_related_records()
{
	response = invokeurl
	[
		url: "https://www.zohoapis.com/crm/v8/Campaigns/6230848000050801316/Contacts?ids=6230848000049796139"
		type: DELETE
		connection:"crm_module"
	];
	info response;
	return "success";
}