void schedule.sending_mail_to_admin()
{
cv_id = {"cvid":"6230848000052475315"};
deals = zoho.crm.getRecords("Deals",1,200,cv_id);
current_day = now.toString("yyyy-MM-dd HH:mm:ss","Asia/Dhaka").toDateTime().getDayOfWeek();
deal_info = List();
for each  deal in deals
{
	if(current_day == ifNull(deal.get("Start_Date"),0).getDayOfWeek())
	{
		deal_map = {
			"Start_Date" : deal.get("Start_Date"),
			"Closing_Date" : deal.get("Closing_Date"),
			"Deal_Name" : deal.get("Deal_Name")
		};
		
		deal_info.add(deal_map);
	}
}
sendmail
[
	from :zoho.adminuserid
	to :"aminalislam4223@gmail.com"
	subject :"to book an appointment with Joe and Client."
	message :deal_info
]
}