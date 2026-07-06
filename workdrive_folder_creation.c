void automation.workdrive_folder_creation(Int deal_id)
{
headers = Map();
headers.put("Accept","application/vnd.api+json");
base_url = "https://www.zohoapis.com";
account_parent_id = "vpmz3e6a636e572034dd38fbf0e7c1315a9ae";
contact_parent_id = "vpmz3ae4eda07b7014aee9ca483ab5c1ce2e7";
deals_folder_id = "vpmz3f2abe6e591734226a8872174ecf033fe";
deal = zoho.crm.getRecordById("Deals",deal_id);
deal_name = ifNull(deal.get("Deal_Name"),"");
account_id = ifNull(ifNull(deal.get("Account_Name"),Map()).get("id"),"");
contact_id = ifNull(ifNull(deal.get("Contact_Name"),Map()).get("id"),"");
account_name = ifNull(ifNull(deal.get("Account_Name"),Map()).get("name"),"");
contact_name = ifNull(ifNull(deal.get("Contact_Name"),Map()).get("name"),"");
////////////////////////////////////////////////////////////////////////////////
if(account_id != "")
{	
	account_resp = ifNull(zoho.crm.getRecordById("Accounts", account_id),map());
	account_folder_id = ifNull(account_resp.get("Workdrive_Account_Folder_ID"),"");
	if(account_folder_id != "")
		{
			sub_folders_resp = invokeurl
			[
				url : base_url+"/workdrive/api/v1/files/" + account_folder_id + "/files?page%5Blimit%5D=50&page%5Boffset%5D=0"
				type :GET
				headers:headers
				connection:"zoho_workdrive_conn"
			];
			if(sub_folders_resp != null){
				temp_deals_folder_id = "";
				temp_contacts_folder_id = "";
				sub_folders_list = ifNull(sub_folders_resp.get("data"),List());
				for each  folder in sub_folders_list{
					folder_name = ifNull(folder.get("attributes").get("name"),"");
					if(folder_name == "Deals"){
						temp_deals_folder_id = ifNull(folder.get("id"),"");
					}
					else if(folder_name == "Contacts"){
						temp_contacts_folder_id = ifNull(folder.get("id"),"");
					}
				}
				if(temp_deals_folder_id == ""){
					deals_folder_id = ifnull(ifNull(zoho.workdrive.createFolder("Deals",account_folder_id,"zoho_workdrive_conn"),map()).get("data").get("id"),"");
				}
				else {
					deals_folder_id = temp_deals_folder_id;
				}
				if(temp_contacts_folder_id == ""){
					contacts_folder_id = ifnull(ifNull(zoho.workdrive.createFolder("Contacts",account_folder_id,"zoho_workdrive_conn"),map()).get("data").get("id"),"");
				}
				else {
					contacts_folder_id = temp_contacts_folder_id;
				}
			}
		}
	else
	{
		account_folder_id = ifNull(ifNull(zoho.workdrive.createFolder(account_name,account_parent_id,"zoho_workdrive_conn"),map()).get("data").get("id"),"");
		contacts_folder_id = ifNull(ifNull(zoho.workdrive.createFolder("Contacts",account_folder_id,"zoho_workdrive_conn"),map()).get("data").get("id"),"");
		deals_folder_id = ifNull(ifNull(zoho.workdrive.createFolder("Deals",account_folder_id,"zoho_workdrive_conn"),map()).get("data").get("id"),"");
		if(contact_name != "")
		{
			contact_folder = ifNull(zoho.workdrive.createFolder(contact_name,contacts_folder_id,"zoho_workdrive_conn"),{});
		}
		update_map = {
			"Workdrive_Account_Folder_ID" : account_folder_id
		};
		zoho.crm.updateRecord("Accounts", account_id, update_map);
	}
}
else if(contact_id != "")
{
	contact_resp = ifNull(zoho.crm.getRecordById("Contacts", contact_id),map());
	contact_folder_id = ifNull(contact_resp.get("Workdrive_Contact_Folder_ID"),"");
	if(contact_folder_id != "")
		{
			sub_folders_resp = invokeurl
			[
				url : base_url+"/workdrive/api/v1/files/" + contact_folder_id + "/files?page%5Blimit%5D=50&page%5Boffset%5D=0"
				type :GET
				headers:headers
				connection:"zoho_workdrive_conn"
			];
			if(sub_folders_resp != null){
				temp_deals_folder_id = "";
				sub_folders_list = ifNull(sub_folders_resp.get("data"),List());
				for each  folder in sub_folders_list{
					folder_name = ifNull(folder.get("attributes").get("name"),"");
					if(folder_name == "Deals"){
						temp_deals_folder_id = ifNull(folder.get("id"),"");
					}
				}
				if(temp_deals_folder_id == ""){
					deals_folder_id = ifnull(ifNull(zoho.workdrive.createFolder("Deals",contact_folder_id,"zoho_workdrive_conn"),map()).get("data").get("id"),"");
				}
				else {
					deals_folder_id = temp_deals_folder_id;
				}
			}
	}
	else
	{
		contact_folder_id = ifNull(ifNull(zoho.workdrive.createFolder(contact_name,contact_parent_id,"zoho_workdrive_conn"),map()).get("data").get("id"),"");
		deals_folder_id = ifNull(ifNull(zoho.workdrive.createFolder("Deals",contact_folder_id,"zoho_workdrive_conn"),map()).get("data").get("id"),"");
		update_map = {
			"Workdrive_Contact_Folder_ID" : contact_folder_id
		};
		zoho.crm.updateRecord("Contacts", contact_id, update_map);
	}
}
info zoho.workdrive.createFolder(deal_name,deals_folder_id,"zoho_workdrive_conn");
}