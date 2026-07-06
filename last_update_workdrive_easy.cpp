void automation.function_easy_workdrive_for_crm(Int deal_id)
{
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
connname = "easyworkdriveforcrm";
org_id_field_name = connname + "__Organization_ID";
api_key_field_name = connname + "__API_KEY";
datacenter_url_field_name = connname + "__Data_Center_URL";
z_api_key_field_name = connname + "__ZAPI_Key";
zuid_field_name = connname + "__ZUID";
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
custom_connection_name = connname + "__zoho__" + "user1@demo4.instawebworks.com.au";
orgid = ifnull(zoho.crm.getOrgVariable(org_id_field_name),"");
apikey = ifnull(zoho.crm.getOrgVariable(api_key_field_name),"");
data_center_url = ifnull(zoho.crm.getOrgVariable(datacenter_url_field_name),"");
headers = {"connname":custom_connection_name,"orgid":orgid,"apikey":apikey,"Accept":"*/*","datacenterurl":data_center_url,"content-type":"application/json"};
base_url = "https://api.easy-pluginz.com/drivemanager/" + connname + "/v3";
ADMIN_API_URL = "https://api.easy-pluginz.com/admin/v2";
SETTING_URL = "https://api.easy-pluginz.com/admin/v2/db/planetscale/clients/settings";
account_parent_folder_id = "r811s983ed03686c349aa9b3200001d228a5a";
parameters = {"settingType":"systemDefined"};
deal = zoho.crm.getRecordById("Deals",deal_id);
deal_name = ifnull(deal.get("Deal_Name"),"");
deal_layout = ifnull(ifnull(deal.get("$layout_id"),Map()).get("name"),"");
deal_stage = ifnull(deal.get("Stage"),"");
account_name = ifnull(ifnull(deal.get("Account_Name"),Map()).get("name"),"");
account_id = ifnull(ifnull(deal.get("Account_Name"),Map()).get("id"),"");
contact_name = ifnull(ifnull(deal.get("Contact_Name"),Map()).get("name"),"");
contact_id = ifnull(ifnull(deal.get("Contact_Name"),Map()).get("id"),"");
account = zoho.crm.getRecordById("Accounts",account_id);
account_folder_id = ifnull(account.get("easyworkdriveforcrm__Workdrive_Folder_ID_EXT"),"");
deals_folder_id = "";
contacts_folder_id = "";
contractual_docs_folder_id = "";
Project_folder_id = "";
if(account_folder_id == "")
{
	account_folder_name = {"name":account_name};
	account_folder_resp = invokeurl
	[
		url :base_url + "/" + account_parent_folder_id
		type :POST
		body:account_folder_name.toString()
		headers:headers
	];
	if(account_folder_resp != null)
	{
		account_folder_id = ifnull(ifnull(account_folder_resp.get("data"),List()).get(0).get("id"),"");
		info account_folder_id;
	}
	update_map = {"easyworkdriveforcrm__Workdrive_Folder_ID_EXT" : account_folder_id};
	zoho.crm.updateRecord("Accounts", account_id, update_map);
	account_sub_folder_id_map = Map();
	account_sub_folder_names = {0:"Deals",1:"Contacts",2:"Contractual Docs",3:"Project"};
	for each  i in account_sub_folder_names.keys()
	{
		info account_sub_folder_names.get(i);
		account_sub_folder_name = {"name":account_sub_folder_names.get(i)};
		account_sub_folder_resp = invokeurl
		[
			url :base_url + "/" + account_folder_id
			type :POST
			body:account_sub_folder_name.toString()
			headers:headers
		];
		account_sub_folder_id = ifnull(ifnull(account_sub_folder_resp.get("data"),{Map()}).get(0).get("id"),"");
		if(account_sub_folder_id != "")
		{
			account_sub_folder_id_map.put(account_sub_folder_names.get(i),account_sub_folder_id);
		}
	}
	info account_sub_folder_id_map;
	deals_folder_id = ifnull(account_sub_folder_id_map.get("Deals"),"");
	contacts_folder_id = ifnull(account_sub_folder_id_map.get("Contacts"),"");
	contractual_docs_folder_id = ifnull(account_sub_folder_id_map.get("Contractual Docs"),"");
	Project_folder_id = ifnull(account_sub_folder_id_map.get("Project"),"");
}
else {
	accounts_sub_folder_resp = invokeurl
	[
		url :base_url + "/" + account_folder_id + "/files?sort=name"
		type :GET
		headers:headers
	];
	if(accounts_sub_folder_resp != null){
		accounts_sub_folder_resp_list = ifnull(accounts_sub_folder_resp.get("data"),List());
		for each  sub_folder in accounts_sub_folder_resp_list
		{
			folder_name = ifnull(sub_folder.get("name"),"");
			if(folder_name == "Deals")
			{
				deals_folder_id = ifnull(sub_folder.get("id"),"");
			}
			if(folder_name == "Contacts"){
				contacts_folder_id = ifnull(sub_folder.get("id"),"");
			}
			if(folder_name == "Contractual Docs"){
				contractual_docs_folder_id = ifnull(sub_folder.get("id"),"");
			}
			if(folder_name = "Project"){
				Project_folder_id = ifnull(sub_folder.get("id"),"");
			}
		}
	}
}
info account_folder_id;
info deals_folder_id;
info contacts_folder_id;
info contractual_docs_folder_id;
info Project_folder_id;

//creating deal
if(deals_folder_id == "")
{
	account_sub_folder_name = {"name":"Deals"};
	account_sub_folder_resp = invokeurl
	[
		url :base_url + "/" + account_folder_id
		type :POST
		body:account_sub_folder_name.toString()
		headers:headers
	];
	info account_sub_folder_resp;
	if(account_sub_folder_resp != null)
	{
		deals_folder_id = ifnull(ifnull(account_sub_folder_resp.get("data"),List()).get(0).get("id"),"");
	}
}
deals_sub_folder_resp = invokeurl
[
	url :base_url + "/" + deals_folder_id + "/files?sort=name"
	type :GET
	headers:headers
];
deal_layout_folder_id = "";
if(deals_sub_folder_resp != null)
{
	deals_sub_folder_resp_list = ifnull(deals_sub_folder_resp.get("data"),List());
	for each  sub_folder in deals_sub_folder_resp_list
	{
		folder_name = ifnull(sub_folder.get("name"),"");
		if(folder_name == deal_layout)
		{
			deal_layout_folder_id = ifnull(sub_folder.get("id"),"");
		}
	}
	if(deal_layout_folder_id == "")
	{
		deal_layout_folder_name = {"name":deal_layout};
		deal_layout_folder_resp = invokeurl
		[
			url :base_url + "/" + deals_folder_id
			type :POST
			body:deal_layout_folder_name.toString()
			headers:headers
		];
		if(deal_layout_folder_resp != null)
		{
			deal_layout_folder_id = ifnull(ifnull(deal_layout_folder_resp.get("data"),List()).get(0).get("id"),"");
		}
	}
	deal_layout_sub_folder_resp = invokeurl
	[
		url :base_url + "/" + deal_layout_folder_id + "/files?sort=name"
		type :GET
		headers:headers
	];
	deal_stage_folder_id = "";
	if(deal_layout_sub_folder_resp != null)
	{
		deal_layout_sub_folder_resp_list = ifnull(deal_layout_sub_folder_resp.get("data"),List());
		for each  sub_folder in deal_layout_sub_folder_resp_list
		{
			folder_name = ifnull(sub_folder.get("name"),"");
			if(folder_name == deal_stage)
			{
				deal_stage_folder_id = ifnull(sub_folder.get("id"),"");
			}
		}
		if(deal_stage_folder_id == "")
		{
			deal_stage_folder_name = {"name":deal_stage};
			deal_stage_folder_resp = invokeurl
			[
				url :base_url + "/" + deal_layout_folder_id
				type :POST
				body:deal_stage_folder_name.toString()
				headers:headers
			];
			if(deal_stage_folder_resp != null)
			{
				deal_stage_folder_id = ifnull(ifnull(deal_stage_folder_resp.get("data"),List()).get(0).get("id"),"");
			}
		}
		deal_folder_name = {"name":deal_name};
		deal_folder_resp = invokeurl
		[
			url :base_url + "/" + deal_stage_folder_id
			type :POST
			body:deal_folder_name.toString()
			headers:headers
		];
		info deal_folder_resp;
		if(deal_folder_resp != null)
		{
			deal_folder_id = ifnull(ifnull(deal_folder_resp.get("data"),List()).get(0).get("id"),"");
		}
		if(deal_folder_id != "")
		{
			deal_map = {"recordId":deal_id.toString(),"moduleName":"Deals"};
			attachment_resp = invokeurl
			[
				url :base_url + "/" + deal_folder_id + "/sync/acctachment"
				type :POST
				body:deal_map.toString()
				headers:headers
			];
			info attachment_resp;
		}
	}
}
//creating contact
if(contacts_folder_id == "")
{
	account_sub_folder_name = {"name":"Contacts"};
	account_sub_folder_resp = invokeurl
	[
		url :base_url + "/" + account_folder_id
		type :POST
		body:account_sub_folder_name.toString()
		headers:headers
	];
	if(account_sub_folder_resp != null)
	{
		contacts_folder_id = ifnull(ifnull(account_sub_folder_resp.get("data"),List()).get(0).get("id"),"");
	}
}
if(contact_name != "")
{
	contact_folder_name = {"name":contact_name};
	contact_folder_name_resp = invokeurl
	[
		url :base_url + "/" + contacts_folder_id
		type :POST
		body:contact_folder_name.toString()
		headers:headers
	];
	if(contact_folder_name_resp != null)
	{
		contact_folder_id = ifnull(ifnull(contact_folder_name_resp.get("data"),List()).get(0).get("id"),"");
		if(contact_folder_id != "")
		{
			contact_map = {"recordId":contact_id.toString(),"moduleName":"Contacts"};
			attachment_resp = invokeurl
			[
				url :base_url + "/" + contact_folder_id + "/sync/acctachment"
				type :POST
				body:contact_map.toString()
				headers:headers
			];
			info attachment_resp;
		}
	}
}
//contactual_docs
if(contractual_docs_folder_id == "")
{
	account_sub_folder_name = {"name":"Contractual Docs"};
	account_sub_folder_resp = invokeurl
	[
		url :base_url + "/" + account_folder_id
		type :POST
		body:account_sub_folder_name.toString()
		headers:headers
	];
	if(account_sub_folder_resp != null)
	{
		contractual_docs_folder_id = ifnull(ifnull(account_sub_folder_resp.get("data"),List()).get(0).get("id"),"");
	}
}
if(contractual_docs_folder_id != "")
{
	account_map = {"recordId":account_id.toString(),"moduleName":"Accounts"};
	attachment_resp = invokeurl
	[
		url :base_url + "/" + contractual_docs_folder_id + "/sync/acctachment"
		type :POST
		body:account_map.toString()
		headers:headers
	];
	info attachment_resp;
}
//project folder 
if(Project_folder_id == ""){
	account_sub_folder_name = {"name":"Project"};
	account_sub_folder_resp = invokeurl
	[
		url :base_url + "/" + account_folder_id
		type :POST
		body:account_sub_folder_name.toString()
		headers:headers
	];
	if(account_sub_folder_resp != null)
	{
		Project_folder_id = ifnull(ifnull(account_sub_folder_resp.get("data"),List()).get(0).get("id"),"");
	}
}
}