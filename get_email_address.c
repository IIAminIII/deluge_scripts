string standalone.get_email_address(int n)
{
	lead_list = zoho.crm.getRecords("Leads").toJsonList();
	
	info {"lead_list" : lead_list.size()};
	email_address_of_nth_record = "";
	count = 0;
// 	if(n > lead_list.size()){
// 		return{
// 			"data" : null,"error" : null,"message" : "invalid range"
// 		};
// 	}
	
	for each lead in lead_list
    {
		count += 1;
		if(count == n){
			email_address_of_nth_record = lead.get("Email");
			break;
		}
    }
	info {"email_address_of_nth_record" : email_address_of_nth_record} ;
	return {"data": lead_list,"error" : null,"message" : "success"};
}