lead_id = "2236049000097999041";
seq_1 = {"A","B","C","D"};
seq_2 = {"A","B","A","B","C","D"};
current_status = ifnull(zoho.crm.getOrgVariable("current_status"),"{}").toMap();
lead_resp = zoho.crm.getRecordById("Leads",lead_id);
lead_created_date = lead_resp.get("Created_Time").getPrefix("T");
lead_count = ifnull(current_status.get("lead_count"),0).toLong();
lead_count = 31;
last_lead_created_date = ifnull(current_status.get("last_lead_created_date"),"2025-01-01");
if(lead_created_date != last_lead_created_date)
{
	lead_count = 0;
}
else
{
	lead_count = lead_count + 1;
}
if(lead_count < 20)
{
	lead_owner = seq_1.get(lead_count % seq_1.size());
}
else
{
	lead_owner = seq_2.get((lead_count - 20) % seq_2.size());
}
upd_map = {"last_lead_created_date":lead_created_date,"lead_count":lead_count};
valueMap = Map();
valueMap.put("apiname","current_status");
valueMap.put("value",upd_map.toString());
resp = zoho.crm.invokeConnector("crm.set",valueMap);
info lead_owner;
return "ok";