string standalone.get_records_using_rest_api()
{
//getting bulk records
records = invokeurl
[
	url :"https://www.zohoapis.com/crm/v8/Children?fields=Email,Name,Nationality,District,Education,Father_Name,National_ID,Step_Mothers_2,Income,Experiences&per_page=200"
	type :get
	connection:"crm_module"
];
info records;
//getting a single record
record = invokeurl
[
	url :"https://www.zohoapis.com/crm/v8/Children/6230848000042867001"
	type :get
	connection:"crm_module"
];
info record;
return "success";
}