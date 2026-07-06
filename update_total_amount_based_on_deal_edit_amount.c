void automation.update_total_amount_based_on_deal_edit_amount(Int Deal_Id)
{
    record = invokeurl
    [
        url :"https://www.zohoapis.com/crm/v8/Deals/" + Deal_Id + "/__timeline?filters=%7B%22field%22%3A%7B%22api_name%22%3A%22source%22%7D%2C%22comparator%22%3A%22equal%22%2C%22value%22%3A%22crm_ui%22%7D"
        type :GET
        connection:"crm_module"
    ];
    old_account_name = record.get("__timeline").get(0).get("field_history").get(0).get("_value").get("old");
    old_account = zoho.crm.searchRecords("Accounts","(Account_Name:equals:" + old_account_name + ")");
    deal = zoho.crm.getRecordById("Deals",Deal_Id);
    deal_amount = deal.get("Amount");
    updated_amount = {"Total_Amount":ifNull(old_account.get(0).get("Total_Amount"),0) - deal_amount};
    zoho.crm.updateRecord("Accounts",old_account.get(0).get("id"),updated_amount);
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