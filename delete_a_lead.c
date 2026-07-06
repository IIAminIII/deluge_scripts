string standalone.delete_a_lead(Int leadID)
{
	delete_lead = Map();
	delete_lead.put("module","Leads");
	delete_lead.put("id",leadID);
	//( TEXT namespace , KEY-VALUE paramMap , ? TRUE/FALSE isloginuser )
	delete_rsp = zoho.crm.invokeConnector("crm.delete",delete_lead);
	info delete_rsp;
	return {"data":delete_rsp,"error":null,"message":"Success"};
}