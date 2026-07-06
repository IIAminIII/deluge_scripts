string standalone.get_a_lead(Int leadId)
{
try 
	{
		result = zoho.crm.getRecordById("Leads",leadId);
		info result;
		return result;
	}
catch (err)
	{
		return {"data":null,"error":err,"message":"error fetching data!"};
	}
return "ok";
}