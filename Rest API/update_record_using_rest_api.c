string standalone.update_a_record_through_rest_api(Int child_id)
{
query_map = {"data":{{"Email":"akaslayer@gmail.com","Name":"SubZero"}}};
child = invokeurl
[
	url :"https://www.zohoapis.com/crm/v8/Children/child_id"
	type :PUT
	body:query_map.toString()
	connection:"crm_module"
];
return "success";
}