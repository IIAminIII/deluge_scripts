string standalone.resetting_deal_name_based_on_acc_name_and_number()
{
	deals = zoho.crm.getRecords("Deals");
	prev_account = null; 
	update_list = List();
	prev_number = 0;
	for each deal in deals
    {
		account = deal.get("Account_Name");
			if(account != null){
				account_name = account.get("name");
				if(prev_account != account_name){
				prev_number = 0;
				arr = prev_number.toList();
				sz = 5 - arr.size();
				counter = (prev_number).leftPad(sz).replaceAll(" ","0");
				prev_account = account_name;		
			}else{
				number = prev_number.toNumber();
				number = number + 1;
				arr = number.toList();
				sz = 5 - arr.size();
				counter = (number).leftPad(sz).replaceAll(" ","0");
				prev_number = number;
			}
			updated_deal_name = "Deal-" + account_name +"-"+ counter;
		}else {
			number = prev_number.toNumber();
			number = number + 1;
			arr = number.toList();
			sz = 5 - arr.size();
			counter = (number).leftPad(sz).replaceAll(" ","0");
			prev_number = number;
			updated_deal_name = "Deal-"+ counter;
		}		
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