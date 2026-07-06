void automation.update_total_amount_after_deleting_a_deal(Int account_id)
{
account = zoho.crm.getRecordById("Accounts",account_id);
related_deals = zoho.crm.getRelatedRecords("Deals","Accounts",account_id);
total_amount = 0;
for each  deal in related_deals
{
	total_amount = total_amount + ifNull(deal.get("Amount"),0);
}
final_amount = {"Total_Amount":total_amount};
zoho.crm.updateRecord("Accounts",account_id,final_amount);
} 