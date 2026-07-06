string standalone.bulk_create_lead()
{
	create_lead_list = list();
	n = 2000;
	counter = ".".leftPad(n).toList("");
	for each index i in counter
    {
		i=i+1;
		date_time = now.toString("yyyy-MM-dd HH:mm:ss","Asia/Dhaka").replaceAll(" ", "T") + "+06:00";
		create_map = {"Company":"BlackRock",  "Last_Name":"Ahmad"+i+"", "First_Name":"Shah","Email":"A.Shah"+i+"@blackrock.com","Date_and_Time":date_time};
		create_lead_list.add(create_map);
		if(create_lead_list.size() == 100){
			zoho.crm.bulkCreate("Leads",create_lead_list);
			create_lead_list = list();
		}
    }
	if(create_lead_list.size() > 0){
			zoho.crm.bulkCreate("Leads",create_lead_list);
			create_lead_list = list();
	}
	return {"message" : "Bulk record created successfully!"};
	
}