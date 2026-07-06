string standalone.count_total_records_based_on_domain(Int x)
{
total_domain = Map();
n = ceil(x / 200);
counter = ".".leftpad(n).toList("");
for each index i in counter
{
	lead_list = zoho.crm.getRecords("Leads",i + 1,200);
	for each  lead in lead_list
	{
		email = lead.get("Email");
		if(email != null)
		{
			domain_name = email.getSuffix("@");
			cnt = ifNull(total_domain.get(domain_name),0);
			total_domain.put(domain_name,cnt + 1);
		}
	}
}
info {"total_domain":total_domain};
return {"data":total_domain,"error":null,"message":"success"};
}