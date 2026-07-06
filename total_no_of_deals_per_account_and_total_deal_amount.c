string standalone.total_no_of_deals_per_account_and_total_deal_amount()
{
deal_list = zoho.crm.getRecords("Deals");
total_no_of_deals_per_account_and_total_amount = Map();

for each  deal in deal_list
{
	account_name = deal.get("Account_Name");
	amount = deal.get("Amount");
	if(account_name != null)
	{
		if(amount == null)
		{
			amount = 0;
		}
		account = account_name.get("name");
		
		if(total_no_of_deals_per_account_and_total_amount.containKey(account)){
			total_cnt = total_no_of_deals_per_account_and_total_amount.get(account).get(0) + 1;
			total_amount = total_no_of_deals_per_account_and_total_amount.get(account).get(1) + amount;
			total_no_of_deals_per_account_and_total_amount.put(account,{total_cnt,total_amount});
		}else {
			total_no_of_deals_per_account_and_total_amount.put(account, {1,amount});
		}
	}
}
return {"data":total_no_of_deals_per_account_and_total_amount,"error":null,"message":"success"};
}