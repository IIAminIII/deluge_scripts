string standalone.update_a_lead(Int LeadId)
{
	update_lead = Map();
	update_lead.put("Industry","Tech");
	update_lead.put("Website","www.blackrock.com");
	update_lead.put("Country_Picklist","Bangladesh");
	update_lead.put("Full_Address","Modina Mosque, Chattogram");
	update_lead_rsp = zoho.crm.updateRecord("Leads",LeadId,update_lead);
	info update_lead_rsp;
	return {"data":update_lead_rsp,"error":null,"message":"success"};
} 