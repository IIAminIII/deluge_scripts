string standalone.get_a_deal(int dealId)
{
	try{
		result = zoho.crm.getRecordById("Deals", dealId);
	
		info result;
        return result;
	}catch(err){
		return {"data" : null,"error":err,"message" : "error fetching data"};
	}
    return "OK";
}