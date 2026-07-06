void automation.sharing_task_to_all_group_member(Int Task_ID)
{
	task = zoho.crm.getRecordById("Tasks", Task_ID);
	owner_id = task.get("Owner").get("id");
	group = invokeurl
		[url:"https://www.zohoapis.com/crm/v8/users/" + owner_id + "/actions/associated_groups"
				  type:GET
			connection:"crm_module"];
	group_id = group.get("user_groups").get(0).get("id");
	group_user = invokeurl
		[url:"https://www.zohoapis.com/crm/v8/settings/user_groups/" + group_id + "/sources?type=users"
				  type:GET
			connection:"crm_module"];
	for each
		user in group_user.get("sources")
		{
			task_map = {"Owner" : {"id" : user.get("source").get("id")}, "Subject" : task.get("Subject"), "Description" : task.get("Description"), "Who_Id" : task.get("Who_Id"), "Status" : task.get("Status"), "Due_Date" : task.get("Due_Date"), "Priority" : task.get("Priority"), "What_Id" : task.get("What_Id"), "Closed_Time" : task.get("Closed_Time"), "Remind_At" : task.get("Remind_At"), "Send_Notification_Email" : task.get("Send_Notification_Email"), "Locked__s" : task.get("Locked__s"), "BEST_TIME" : task.get("BEST_TIME"), "$se_module" : "Accounts"};
			if (user.get("source").get("id") != task.get("Owner").get("id"))
			{
				task_resp = zoho.crm.createRecord("Tasks", task_map);
			}
		}
}