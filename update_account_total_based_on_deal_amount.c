void automation.update_account_total_based_on_deal_amount(Int Deal_Id)
{
	deal = zoho.crm.getRecordById("Deals",Deal_Id);
	account = deal.get("Account_Name");
	if(account != null)
	{
		account_id = account.get("id");
	}
	reated_records = zoho.crm.getRelatedRecords("Deals","Accounts",account_id);
	total_amount = 0;
	for each  deal in reated_records
	{
		total_amount = total_amount + ifNull(deal.get("Amount"),0);
	}
	final_total = {"Total_Amount":total_amount};
	zoho.crm.updateRecord("Accounts",account_id,final_total);
}   