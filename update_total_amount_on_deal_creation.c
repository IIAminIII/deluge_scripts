void automation.update_total_amount_on_deal_creation(Int DealId)
{
deal = zoho.crm.getRecordById("Deals",DealId);
deal_amount = ifNull(deal.get("Amount"),0);
account_id = ifNull(deal.get("Account_Name").get("id"),0);
account = zoho.crm.getRecordById("Accounts",account_id);
account_amount = ifNull(account.get("Total_Amount"),0);
total_amount = {"Total_Amount":deal_amount + account_amount};
zoho.crm.updateRecord("Accounts",account_id,total_amount);
}