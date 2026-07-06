string standalone.resetting_deal_name_based_on_month_and_year()
{
	
	deals = zoho.crm.getRecords("Deals");
	prev_year = null;
	prev_month = null;
	update_list = List();
	for each deal in deals
    {
		year = deal.get("Created_Time").subString(0,7).getPrefix("-");
		month = deal.get("Created_Time").subString(0,7).getSuffix("-");
		if(prev_year != year){
			prev_number = 0;
			arr = prev_number.toList();
			sz = 5 - arr.size();
			counter = (prev_number).leftPad(sz).replaceAll(" ","0");
			prev_year = year;		
		}else{
			if(prev_month != month){
				prev_number = 0;
				arr = prev_number.toList();
				sz = 5 - arr.size();
				counter = (prev_number).leftPad(sz).replaceAll(" ","0");	
				prev_month = month;	
			}else{
				number = prev_number.toNumber();
				number = number + 1;
				arr = number.toList();
				sz = 5 - arr.size();
				counter = (number).leftPad(sz).replaceAll(" ","0");
				prev_number = number;
			}
		}
		updated_deal_name = "Deal-" + year +"-"+ month +"-"+ counter;
		deal_map = {
			"id" : deal.get("id"),
			"Deal_Name" : updated_deal_name
		};
		update_list.add(deal_map);	
		if(update_list.size() == 100){
			zoho.crm.bulkUpdate("Deals", update_list);
			update_list = List();
		}
    }
	if(update_list.size() > 0){
		zoho.crm.bulkUpdate("Deals", update_list);
		update_list = List();
	}	
	return "success";
}