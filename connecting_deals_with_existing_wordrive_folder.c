void automation.connecting_deals_with_existing_wordrive_folder(Int deal_id)
{
headers = Map();
headers.put("Accept","application/vnd.api+json");
base_url = "https://www.zohoapis.com/workdrive";
account_parent_id = "vpmz3e6a636e572034dd38fbf0e7c1315a9ae";
contact_parent_id = "vpmz3ae4eda07b7014aee9ca483ab5c1ce2e7";
deals_folder_id = "vpmz3f2abe6e591734226a8872174ecf033fe";
team_id = "t001h352cdd80d64344fb867e132663b54ba9";
deal = zoho.crm.getRecordById("Deals",deal_id);
deal_name = ifNull(deal.get("Deal_Name"),"");
account_id = ifNull(ifNull(deal.get("Account_Name"),Map()).get("id"),"");
contact_id = ifNull(ifNull(deal.get("Contact_Name"),Map()).get("id"),"");
account_name = ifNull(ifNull(deal.get("Account_Name"),Map()).get("name"),"");
contact_name = ifNull(ifNull(deal.get("Contact_Name"),Map()).get("name"),"");
////////////////////////////////////////////////////////////////////////////////
if(account_id != "")
{
	account_folders_resp = invokeurl
	[
		url :base_url + "/api/v1/teams/" + team_id + "/records?search%5Bname%5D=" + account_name + "&filter%5BparentId%5D=" + account_parent_id
		type :GET
		headers:headers
		connection:"zoho_workdrive_conn"
	];
	account_folders_list = ifNull(account_folders_resp.get("data"),{Map()});
	info account_folders_list;
	if(account_folders_list.size() > 0)
	{
		for each  folder in account_folders_list
		{
			folder_name = ifNull(folder.get("attributes").get("name"),"");
			if(folder_name == account_name)
			{
				account_folder_id = ifNull(folder.get("id"),"");
				break;
			}
		}
		info account_folder_id;
		sub_folders_resp = invokeurl
		[
			url :base_url + "/api/v1/files/" + account_folder_id + "/files?page%5Blimit%5D=50&page%5Boffset%5D=0"
			type :GET
			headers:headers
			connection:"zoho_workdrive_conn"
		];
		if(sub_folders_resp != null)
		{
			temp_deals_folder_id = "";
			temp_contacts_folder_id = "";
			sub_folders_list = ifNull(sub_folders_resp.get("data"),List());
			for each  folder in sub_folders_list
			{
				folder_name = ifNull(folder.get("attributes").get("name"),"");
				if(folder_name == "Deals")
				{
					temp_deals_folder_id = ifNull(folder.get("id"),"");
				}
				else if(folder_name == "Contacts")
				{
					temp_contacts_folder_id = ifNull(folder.get("id"),"");
				}
			}
			if(temp_deals_folder_id == "")
			{
				deals_folder_id = ifnull(ifNull(zoho.workdrive.createFolder("Deals",account_folder_id,"zoho_workdrive_conn"),Map()).get("data").get("id"),"");
			}
			else
			{
				deals_folder_id = temp_deals_folder_id;
			}
			if(temp_contacts_folder_id == "")
			{
				contacts_folder_id = ifnull(ifNull(zoho.workdrive.createFolder("Contacts",account_folder_id,"zoho_workdrive_conn"),Map()).get("data").get("id"),"");
			}
			else
			{
				contacts_folder_id = temp_contacts_folder_id;
			}
		}
	}
	else
	{
		account_folder_id = ifNull(ifNull(zoho.workdrive.createFolder(account_name,account_parent_id,"zoho_workdrive_conn"),Map()).get("data").get("id"),"");
		contacts_folder_id = ifNull(ifNull(zoho.workdrive.createFolder("Contacts",account_folder_id,"zoho_workdrive_conn"),Map()).get("data").get("id"),"");
		deals_folder_id = ifNull(ifNull(zoho.workdrive.createFolder("Deals",account_folder_id,"zoho_workdrive_conn"),Map()).get("data").get("id"),"");
		if(contact_name != "")
		{
			contact_folder = ifNull(zoho.workdrive.createFolder(contact_name,contacts_folder_id,"zoho_workdrive_conn"),{});
		}
	}
}
else if(contact_id != "")
{
	contact_folders_resp = invokeurl
	[
		url :base_url + "/api/v1/teams/" + team_id + "/records?search%5Bname%5D=" + contact_name + "&filter%5BparentId%5D=" + contact_parent_id
		type :GET
		headers:headers
		connection:"zoho_workdrive_conn"
	];
	contact_folders_list = ifNull(contact_folders_resp.get("data"),{Map()});
	if(contact_folders_list.size() > 0)
	{
		for each  folder in contact_folders_list
		{
			folder_name = ifNull(folder.get("attributes").get("name"),"");
			info folder_name;
			if(folder_name == contact_name)
			{
				contact_folder_id = ifNull(folder.get("id"),"");
				break;
			}
		}
		sub_folders_resp = invokeurl
		[
			url :base_url + "/api/v1/files/" + contact_folder_id + "/files?page%5Blimit%5D=50&page%5Boffset%5D=0"
			type :GET
			headers:headers
			connection:"zoho_workdrive_conn"
		];
		if(sub_folders_resp != null)
		{
			temp_deals_folder_id = "";
			sub_folders_list = ifNull(sub_folders_resp.get("data"),List());
			for each  folder in sub_folders_list
			{
				folder_name = ifNull(folder.get("attributes").get("name"),"");
				if(folder_name == "Deals")
				{
					temp_deals_folder_id = ifNull(folder.get("id"),"");
					break;
				}
			}
			if(temp_deals_folder_id == "")
			{
				deals_folder_id = ifnull(ifNull(zoho.workdrive.createFolder("Deals",account_folder_id,"zoho_workdrive_conn"),Map()).get("data").get("id"),"");
			}
			else
			{
				deals_folder_id = temp_deals_folder_id;
			}
		}
	}
	else
	{
		contact_folder_id = ifNull(ifNull(zoho.workdrive.createFolder(contact_name,contact_parent_id,"zoho_workdrive_conn"),Map()).get("data").get("id"),"");
		deals_folder_id = ifNull(ifNull(zoho.workdrive.createFolder("Deals",contact_folder_id,"zoho_workdrive_conn"),Map()).get("data").get("id"),"");
	}
}
info zoho.workdrive.createFolder(deal_name,deals_folder_id,"zoho_workdrive_conn");
}