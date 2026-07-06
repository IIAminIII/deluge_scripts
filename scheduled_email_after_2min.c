void automation.scheduled_email_after_2min(Int deal_id)
{
current_day = now.toString("yyyy-MM-dd HH:mm:ss","Asia/Dhaka").toDateTime().getDayOfWeek();
today = now.toString("yyyy-MM-dd HH:mm:ss+06:00","Asia/Dhaka").replaceAll(" ","T");
query_map = {"select_query":"select Deal_Name,Start_Date,Closing_Date from Deals where ((Start_Date <= " + today + ") and (Closing_Date >= " + today + ")) limit 100"};
response = invokeurl
[
	url :"https://www.zohoapis.com/crm/v8/coql"
	type :POST
	parameters:query_map.toString()
	connection:"coql_connection"
];
deal_info = list();
for each  deal in response.get("data")
{
	if(current_day == deal.get("Start_Date").getDayOfWeek())
	{
		deal_info.add(deal);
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