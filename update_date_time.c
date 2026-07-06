string button.update_date_time()
{
n = 20;
counter = ".".leftPad(n).toList("");
update_list = list();
for each index i in counter
{
	lead_list = zoho.crm.getRecords("Leads",i + 1,100);
	for each  lead in lead_list
	{
		lead_id = lead.get("id");
		date_time = now.toString("yyyy-MM-dd HH:mm:ss","Asia/Dhaka").replaceAll(" ","T") + "+06:00";
		new_map = {"id":lead_id,"Date_and_Time":date_time};
		update_list.add(new_map);
	}
	if(update_list.size() == 100)
	{
		zoho.crm.bulkUpdate("Leads",update_list);
		update_list = list();
	}
}
if(update_list.size() > 0){
	zoho.crm.bulkUpdate("Leads",update_list);
	update_list = list();
}
return {"Successfully Updated Date and Time"};
}