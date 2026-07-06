string standalone.fetching_all_deals_contains_option1_and_closed_in_45_mins()
{
// 	info zoho.crm.getRecords("users"); // get time_zone from here
//( TEXT module , TEXT criteria , ? NUMBER page , ? NUMBER perPage , ? KEY-VALUE optionalDataMap , ? TEXT connections )
qualified_deal_list = zoho.crm.searchRecords("Deals","(Stage:equals:Qualification)");
// start_time = zoho.currenttime.addHour(13).subMinutes(45);
start_time = now.subMinutes(45).toString("yyyy-MM-dd HH:mm:ss","Asia/Dhaka");

end_time = now.toString("yyyy-MM-dd HH:mm:ss","Asia/Dhaka");
info {"start_time":start_time,"end_time":end_time};
filtered_deals = list();
for each  deal in qualified_deal_list
{
	closed_time = deal.get("Closed_Time");
	if(closed_time != null)
	{
		closed_time = closed_time.subString(0,19).replaceAll("T"," ").toDateTime();
		check_type = deal.get("Multi_Select_type").contains("Option 1");
		if(closed_time >= start_time && closed_time <= end_time && check_type == true)
		{
			info {"closed_time":closed_time};
			filtered_deals.add(deal);
		}
	}
}
return {"data":filtered_deals,"error":null,"message":"success"};
}