string standalone.delete_record_using_rest_api(Int child_id)
{
record = invokeurl
[
	url :"https://www.zohoapis.com/crm/v8/Children/child_id"
	type :delete
	connection:"crm_module"
];
return "success";
}