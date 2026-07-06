string button.change_owner(String Lead_ids)
{
	login_email = zoho.loginuserid;
	update_list = List();
for each
	lead in Lead_ids.toList("|||")
	{
		lead_map = {"id" : lead, "Owner" : {"email" : login_email}};
		update_list.add(lead_map);
		if (update_list.size() == 100)
		{
			zoho.crm.bulkUpdate("Leads", update_list);
			update_list = List();
		}
	}
if (update_list.size() > 0)
{
	zoho.crm.bulkUpdate("Leads", update_list);
	update_list = List();
}
return "success";
}