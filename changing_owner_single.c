string button.making_record_owner_details_view(String LeadId)
{
	user_email = zoho.loginuserid;
// 	info user_email;
	userid = zoho.crm.searchRecords("users","(email:equals:" + user_email + ")").get("users").get(0).get("id");
// 	info userid;
	lead = zoho.crm.getRecordById("Leads",LeadId);
	lead_map = {"Owner":{"id":userid}};
	zoho.crm.updateRecord("Leads",LeadId,lead_map);
	return "success";
}

