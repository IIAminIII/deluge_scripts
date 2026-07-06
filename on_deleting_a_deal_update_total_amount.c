void automation.on_deleting_a_deal_update_total_amount(Int Account_Id)
{
    account = zoho.crm.getRecordById("Accounts", Account_Id);
    if (account != null)
    {
        if (account.get("Type") == "Active")
        {
            related_deals = zoho.crm.getRelatedRecords("Deals", "Accounts", Account_Id);
            total_amount = 0;
        for each
            deal in related_deals
            {
                total_amount = total_amount + ifNull(deal.get("Amount"), 0);
            }
        final_amount = {"Total_Amount" : total_amount};
        zoho.crm.updateRecord("Accounts", Account_Id, final_amount);
        }
    }
}