string standalone.delete_a_note_using_rest_api()
{
	response = invokeurl
	[
		url: "https://www.zohoapis.com/crm/v8/Notes?ids=6230848000050724018"
		type: DELETE
		connection:"crm_module"
	];
	info response;
	return "success";
}