string standalone.round_robin_distribution_login()
{
	query_map = {"cvid" : 6230848000052829272};
	lead_list = List();
	query_map.put("sort_order", "asc"); 
 	query_map.put("sort_by", "Created_Time"); 
	leads = zoho.crm.getRecords("Leads",1,200,query_map);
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
	info lead_list;
	if(lead_list.size() > 0){
		zoho.crm.bulkUpdate("Leads", lead_list);
		lead_list = List();
	}
	info total_lead_count;
/*
	lead_sz = 100;
	n = ".".leftPad(lead_sz).toList("");
	for each index i in n {
		total_lead_count = i + 1; 
		count = total_lead_count % 4;
		if(total_lead_count <= 20){
			if(count == 1){
				lead_list.add("A");
			}
			else if(count == 2){
				lead_list.add("B");
			}
			else if(count == 3){
				lead_list.add("C");
			} 
			else {
				lead_list.add("D");
			}
		}else {
			count = total_lead_count % 6;

			if(count == 1){
				lead_list.add("C");
			}
			else if(count == 2){
				lead_list.add("D");
			}
			else{
				if(count % 2 == 0){
					lead_list.add("B");
				}
				else {
					lead_list.add("A");
				}
			}
		}
	}
	info lead_list;
	*/
	return "success";
	
}