string standalone.related_records_of_a_deleted_record()
{
	response = invokeurl
	[
		url: "https://www.zohoapis.com/crm/v8/Campaigns/deleted/6230848000050801329/Contacts?fields=Owner,Parent_Id,Account_Name"
		type: GET
		connection:"crm_module"
	];
	info response;
	return "success";
}
