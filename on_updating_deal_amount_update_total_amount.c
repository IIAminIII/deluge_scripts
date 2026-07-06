void automation.on_updating_deal_amount_update_total_amount(Int account_id)
{
    account = zoho.crm.getRecordById("Accounts", account_id);
    if (account != null)
    {
        if (account.get("Type") == "Active")
        {
            reated_records = zoho.crm.getRelatedRecords("Deals", "Accounts", account_id);
            total_amount = 0;
        for each
            deal in reated_records
            {
                total_amount = total_amount + ifNull(deal.get("Amount"), 0);
            }
        final_total = {"Total_Amount" : total_amount};
        zoho.crm.updateRecord("Accounts", account_id, final_total);
        }
    }
}