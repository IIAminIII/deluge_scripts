string standalone.fetching_all_deals_with_condition()
{
	
	//( TEXT module , TEXT criteria , ? NUMBER page , ? NUMBER perPage , ? KEY-VALUE optionalDataMap , ? TEXT connections )
	searchResp = zoho.crm.searchRecords("Deals", "(Stage:equals:Negotiation)");
	
	info {"searchResp" : searchResp};
	
	today = zoho.currentdate.toDate();
	conditionalDate = today.subMonth(1);
	info {"conditionalDate" : conditionalDate};
	
	finalResult = list();
	
	for each deal in searchResp
    {
		amount = deal.get("Amount");
		newDate = deal.get("Created_Time").toDate();
		
		if(amount > 50000 && newDate >= conditionalDate){
			finalResult.add(deal);
		}
    }
	info {"finalResult" : finalResult};
	
	return {"data" : finalResult,"error":null,"message":"success"};
}