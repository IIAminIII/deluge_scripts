string standalone.fetching_all_deals_contains_option1_and_closed_in_30_days()
{
//( TEXT module , TEXT criteria , ? NUMBER page , ? NUMBER perPage , ? KEY-VALUE optionalDataMap , ? TEXT connections )
qualified_deal_list = zoho.crm.searchRecords("Deals","(Stage:equals:Qualification)");
starting_date = zoho.currentdate.subMonth(1);
end_date = zoho.currentdate;
info {"starting_date":starting_date,"end_date":end_date};
filtered_deals = list();
	for each  deal in qualified_deal_list
	{
		closed_time = deal.get("Closed_Time");
		if(closed_time != null){
			closed_time = closed_time.subString(0,10).toDate();
			info{"closed_time" : closed_time};
			check_type = deal.Multi_Select_type.contains("Option 1"); // there is other way to do it which is common for ex : deal.get("Multi_Select_type").contains("Option 1");


			if(closed_time >= starting_date && closed_time <= end_date && check_type == true)
			{
				filtered_deals.add(deal);
			}
		}
			
	}
	return {"data":filtered_deals,"error":null,"message":"success"};
}

