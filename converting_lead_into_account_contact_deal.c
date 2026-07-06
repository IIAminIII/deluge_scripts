string button.converting_lead_into_account_contact_deal(String Lead_Id)
{
lead = zoho.crm.getRecordById("Leads",Lead_Id);
deal_map = Map();
contact_map = Map();
account_map = {"Account_Name":lead.get("Company"),"Acc_Email":lead.get("Email"),"Description":lead.get("Description"),"Phone":lead.get("Phone"),"Billing_City":lead.get("City"),"Billing_Country":lead.get("Country"),"Billing_State":lead.get("State"),"Billing_Street":lead.get("Street"),"Annual_Revenue":lead.get("Annual_Revenue")};
attachment_list = invokeurl
[
	url :"https://www.zohoapis.com/crm/v8/Leads/" + Lead_Id + "/Attachments?fields=id,Owner,File_Name,Created_Time,Parent_Id"
	type :GET
	connection:"crm_module"
];
notes = zoho.crm.getRelatedRecords("Notes","Leads",Lead_Id);
open_activities = invokeurl
[
	url :"https://www.zohoapis.com/crm/v8/Leads/" + Lead_Id + "/Activities_Chronological_View?fields=Call_Start_Time,Status,Subject"
	type :GET
	connection:"crm_module"
];
closed_activities = invokeurl
[
	url :"https://www.zohoapis.com/crm/v8/Leads/" + Lead_Id + "/Activities_Chronological_View_History?fields=Status,Call_Start_Time,Owner,Status,Subject"
	type :GET
	connection:"crm_module"
];
name = lead.get("Company");
account_resp = zoho.crm.searchRecords("Accounts","(Account_Name:equals:" + name + ")");
if(account_resp.size() > 0)
{
	deal_map.put("Account_Name",{"id":account_resp.get(0).get("id")});
	contact_map.put("Account_Name",{"id":account_resp.get(0).get("id")});
}
else
{
	info "iam inside";
	resp = zoho.crm.createRecord("Accounts",account_map);
	info resp;
	deal_map.put("Account_Name",{"id":resp.get("id")});
	contact_map.put("Account_Name",{"id":resp.get("id")});
}
email = lead.get("Email");
contact_resp = zoho.crm.searchRecords("Contacts","(Email:equals:" + email + ")");
if(contact_resp.size() > 0)
{
	deal_map.put("Contact_Name",{"id":contact_resp.get(0).get("id")});
}
else
{
	contact_map_updated = {"Last_Name":lead.get("Last_Name"),"Phone":lead.get("Phone"),"Email":lead.get("Email"),"Description":lead.get("Description"),"Lead_Source":lead.get("Lead_Source"),"Account_Name":{"id":resp.get("id"),"Mailing_City":lead.get("City"),"Mailing_Country":lead.get("Country"),"Mailing_State":lead.get("State"),"Mailing_Street":lead.get("Street"),"Title":lead.get("Title")}};
	contact_map.putAll(contact_map_updated);
	info zoho.crm.createRecord("Contacts",contact_map);
}
deal_map_updated = {"Deal_Name":lead.get("Last_Name"),"Description":lead.get("Description"),"Lead_Source":lead.get("Lead_Source"),"Pipeline":"Pipeline","Stage":"Qualification"};
deal_map.putAll(deal_map_updated);
deal_resp = zoho.crm.createRecord("Deals",deal_map);

deal_id = deal_resp.get("id");
for each  attachment in attachment_list.get("data")
{
	id = attachment.get("id");
	downloaded_attachment = invokeurl
	[
		url :"https://www.zohoapis.com/crm/v8/Leads/" + Lead_Id + "/Attachments/" + id + ""
		type :GET
		connection:"crm_module"
	];
	zoho.crm.attachFile("Deals",deal_id,downloaded_attachment);
}
note_list = List();
for each  note in notes
{
	title = note.get("Note_Title");
	content = note.get("Note_Content");
	note_map = {"Note_Title":title,"Note_Content":content};
	note_list.add(note_map);
}
params = Map();
params.put("data",note_list);
record = invokeurl
[
	url :"https://www.zohoapis.com/crm/v8/Deals/" + deal_id + "/Notes"
	type :POST
	body:params.toString()
	connection:"crm_module"
];
for each  activity in open_activities.get("data")
{
	mod = activity.get("$module");
	id = activity.get("id");
	activity_map = {"$se_module":"Deals","What_Id":{"id":deal_id}};
	info zoho.crm.updateRecord("" + mod + "",id,activity_map);
}
for each  activity in closed_activities.get("data")
{
	mod = activity.get("$module");
	id = activity.get("id");
	activity_map = {"$se_module":"Deals","What_Id":{"id":deal_id}};
	info zoho.crm.updateRecord("" + mod + "",id,activity_map);
}
delete_lead = Map();
delete_lead.put("module","Leads");
delete_lead.put("id",Lead_Id);
delete_rsp = zoho.crm.invokeConnector("crm.delete",delete_lead);
return "success";
}