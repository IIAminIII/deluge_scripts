string standalone.create_note_in_module()
{
query_map = {"data":{{"Note_Title":"contacted","Note_Content":"Need to do further tracking"}}};
record = invokeurl
[
	url :"https://www.zohoapis.com/crm/v8/Children/6230848000050749005/Notes"
	type :POST
	body:query_map.toString()
	connection:"crm_module"
];
info record;
return "success";
}