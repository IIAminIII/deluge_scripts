void automation.closing_all_task_after_one_task_is_closed(Int task_id)
{
task = zoho.crm.getRecordById("Tasks",task_id);
owner_id = task.get("Owner").get("id");
group = invokeurl
[
	url :"https://www.zohoapis.com/crm/v8/users/" + owner_id + "/actions/associated_groups"
	type :GET
	connection:"crm_module"
];
group_id = group.get("user_groups").get(0).get("id");
contact_id = task.get("Who_Id").get("id");
related_records = zoho.crm.getRelatedRecords("Tasks","Contacts",contact_id);
info related_records;
update_list = List();
for each  record in related_records
{
	record_owner_id = record.get("Owner").get("id");
	group = invokeurl
	[
		url :"https://www.zohoapis.com/crm/v8/users/" + record_owner_id + "/actions/associated_groups"
		type :GET
		connection:"crm_module"
	];
	record_group_id = ifNull(group.get("user_groups").get(0).get("id"),0);
	if(record_group_id == group_id)
	{
		task_map = {"id":record.get("id"),"Status":"Completed"};
		update_list.add(task_map);
	}
}
info zoho.crm.bulkUpdate("Tasks",update_list);
}