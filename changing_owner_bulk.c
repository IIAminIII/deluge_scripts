string button.making_record_owner_utility_view(Map crmAPIRequest)
{
request = crmAPIRequest.toMap();
cv_id = request.get("params").get("cvid");
lead_map = {"cvid":cv_id};
user_email = zoho.loginuserid;
user_id = zoho.crm.searchRecords("users","(email:equals:" + user_email + ")").get("users").get(0).get("id");
update_list = List();
leads = zoho.crm.getRecords("Leads",1,200,lead_map);
for each  lead in leads
{
	lead_map = {"id":lead.get("id"),"Owner":{"id":user_id}};
	update_list.add(lead_map);
	if(update_list.size() == 100)
	{
		zoho.crm.bulkUpdate("Leads",update_list);
		update_list = List();
	}
}
if(update_list.size() > 0)
{
	zoho.crm.bulkUpdate("Leads",update_list);
	update_list = List();
}
return "success";
}