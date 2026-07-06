string standalone.optimized_round_robin()
{
	today = now.toString("yyyy-MM-dd 00:00:00","Asia/Dhaka").replaceAll(" ","T")+"+06:00";
	info today;
	queryMap = Map();
	queryMap.put("select_query", "select Last_Name,id from Leads where Created_Time >= '"+today+"' order by Created_Time, id asc limit 0, 2000");
	resp = invokeurl
	[
		url :"https://www.zohoapis.com/crm/v8/coql"
		type :POST
		parameters: queryMap.toString()
		connection:"coql_connection"
	];
	leads = ifNull(resp.get("data"),{});
	info leads;
	lead_list = List();
	total_lead_count = 0;
	for each lead in leads
    {		
		lead_map = Map();
		total_lead_count += 1;
		count = total_lead_count % 4;
		if(total_lead_count <= 20){
			if(count == 1){
				lead_map.put("id" , lead.get("id"));
				lead_map.put("Assigned_To","A");
			}
			else if(count == 2){
				lead_map.put("id" , lead.get("id"));
				lead_map.put("Assigned_To","B");
			}
			else if(count == 3){
				lead_map.put("id" , lead.get("id"));
				lead_map.put("Assigned_To","C");
			} 
			else {
				lead_map.put("id" , lead.get("id"));
				lead_map.put("Assigned_To","D");
			}
		}else {
			count = total_lead_count % 6;

			if(count == 1){
				lead_map.put("id" , lead.get("id"));
				lead_map.put("Assigned_To","C");
			}
			else if(count == 2){
				lead_map.put("id" , lead.get("id"));
				lead_map.put("Assigned_To","D");
			}
			else{
				if(count % 2 == 0){
					lead_map.put("id" , lead.get("id"));
					lead_map.put("Assigned_To","B");
				}
				else {
					lead_map.put("id" , lead.get("id"));
					lead_map.put("Assigned_To","A");
				}
			}
		}
		lead_list.add(lead_map);
		if(lead_list.size() == 100){
			zoho.crm.bulkUpdate("Leads", lead_list);
			lead_list = List();
		}
    }
	info  lead_list;
	if(lead_list.size() > 0){
		zoho.crm.bulkUpdate("Leads", lead_list);
		lead_list = List();
	}
	
	info total_lead_count;
	
	
	return "success";
}