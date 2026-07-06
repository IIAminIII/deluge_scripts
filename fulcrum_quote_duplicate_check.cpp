void automation.sync_crm_quote_from_fulcrum_quote(String fulcrum_quote_id)
{
    header_map = {"Content-Type" : "application/json", "accept" : "application/json", "Authorization" : "Bearer eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJOYW1lIjoiWm9obyBDUk0iLCJSZXZvY2F0aW9uSWQiOiI0YjhiM2E1Mi1lMjc1LTRkM2EtYTE5YS0wOGM2YmI0MGJjNDUiLCJleHAiOjI4NDAwMzI4MDAsImlzcyI6Im1hcmlldHRhc2hlZXRtZXRhbC5mdWxjcnVtcHJvLmNvbSIsImF1ZCI6Im1hcmlldHRhc2hlZXRtZXRhbCJ9.mIGfN_7meAkT76LvbWbYzISf6Oh8uuuZIUV7LxJv9ks"};
    params = Map();
    quote = invokeurl
        [url:"https://api.fulcrumpro.com/api/quotes/" + fulcrum_quote_id + ""
               type:GET
            headers:header_map];
    info quote;
    line_items = invokeurl
        [url:"https://api.fulcrumpro.com/api/quotes/" + fulcrum_quote_id + "/part-line-items/list"
                  type:POST
            parameters:params.toString()
               headers:header_map];
    raw_ids = list();
for each
    li in line_items
    {
        raw_ids.add(ifnull(li.get("itemId"), ""));
        if (line_items.size() == 20)
        {
            coql = {"select_query" : "select Fulcrum_Id, id from Products where Fulcrum_Id in ('" + raw_ids.toString("','") + "')"};
            raw_ids = List();
        }
    }
if (line_items.size() > 0)
{
    coql = {"select_query" : "select Fulcrum_Id, id from Products where Fulcrum_Id in ('" + raw_ids.toString("','") + "')"};
}
id_map = Map();
resp = invokeurl
    [url:"https://www.zohoapis.com/crm/v8/coql"
              type:POST
        parameters:coql.toString()
        connection:"seam_crm_conn"];
info resp;
for each
    r in ifnull(resp.get("data"), list())
    {
        id_map.put(ifnull(r.get("Fulcrum_Id"), ""), ifnull(r.get("id"), ""));
    }
info id_map;
product_list = list();
for each
    item in line_items
    {
        item_fulcrum_id = ifnull(item.get("itemId"), "");
        product_crm_id = ifnull(id_map.get(item_fulcrum_id), "");
        qty = ifnull(item.get("quantity"), 0);
        price = ifnull(item.get("price"), 0);
        product_map = {"product" : {"id" : product_crm_id}, "quantity" : qty, "Discount" : ifnull(item.get("discountAmount"), 0), "total_after_discount" : qty, "net_total" : ifnull(item.get("preDiscountSubTotal"), 0), "book" : null, "Tax" : 0, "list_price" : price, "unit_price" : price, "total" : ifnull(item.get("subTotal"), 0), "Line_Item_ID" : product_crm_id, "product_description" : ifnull(item.get("description"), ""), "line_tax" : {}};
        product_list.add(product_map);
    }
info product_list;
fulcrum_customer_id = ifnull(quote.get("customerId"), "");
account_search = zoho.crm.searchRecords("Accounts", "(Fulcrum_ID:equals:" + fulcrum_customer_id + ")", 1, 10, {"delay" : false});
account_id = ifnull(ifnull(account_search, list()).get(0).get("id"), "");
if (account_id != "")
{
    quoted_date = "";
    if (quote.get("quotedDate") != null)
    {
        quoted_date = quote.get("quotedDate").toString("yyyy-MM-dd'T'HH:mm:ss");
    }
    billing = ifnull(quote.get("billingAddress"), Map());
    shipping0 = ifnull(ifnull(quote.get("shippingAddresses"), list()).get(0), Map());
    currency = ifnull(quote.get("currencyInfo"), Map());
    quote_map = {"Subject" : fulcrum_quote_id, "Account_Name" : {"id" : account_id}, "Raw_JSON" : quote.toString(), "Fulcrum_Quote_ID" : fulcrum_quote_id, "Fulcrum_Customer_ID" : fulcrum_customer_id, "Fulcrum_Number" : ifnull(quote.get("number"), "") + "", "Quoted_Date" : quoted_date, "Status" : ifnull(quote.get("status"), ""), "Currency_ID" : ifnull(currency.get("id"), ""), "Document_Currency_Code" : ifnull(currency.get("documentCurrencyCode"), ""), "Total_In_Primary_Currency" : ifnull(quote.get("totalInPrimaryCurrency").toString(), ""), "Primary_Currency_Code" : ifnull(currency.get("primaryCurrencyCode"), ""), "Exchange_Rate" : ifnull(currency.get("exchangeRate"), 0), "Exchange_Rate_Error" : ifnull(currency.get("exchangeRateError"), ""), "Opportunity" : ifnull(quote.get("opportunity"), ""), "Sales_Person_Id" : ifnull(quote.get("salesPersonId"), ""), "Billing_Name" : ifnull(billing.get("name"), ""), "Billing_Address1" : ifnull(billing.get("address1"), ""), "Billing_Address2" : ifnull(billing.get("address2"), ""), "Billing_Address3" : ifnull(billing.get("address3"), ""), "Billing_City" : ifnull(billing.get("city"), ""), "Billing_State_Province" : ifnull(billing.get("stateProvince"), ""), "Billing_Postal_Code" : ifnull(billing.get("postalCode"), ""), "Billing_Country" : ifnull(billing.get("country"), ""), "Billing_Phone" : ifnull(billing.get("phone"), ""), "Billing_Email" : ifnull(billing.get("email"), ""), "Shipping_Name" : ifnull(shipping0.get("name"), ""), "Shipping_Address1" : ifnull(shipping0.get("address1"), ""), "Shipping_Address2" : ifnull(shipping0.get("address2"), ""), "Shipping_Address3" : ifnull(shipping0.get("address3"), ""), "Shipping_City" : ifnull(shipping0.get("city"), ""), "Shipping_State_Province" : ifnull(shipping0.get("stateProvince"), ""), "Shipping_Postal_Code" : ifnull(shipping0.get("postalCode"), ""), "Shipping_Country" : ifnull(shipping0.get("country"), ""), "Shipping_Phone" : ifnull(shipping0.get("phone"), ""), "Shipping_Email" : ifnull(shipping0.get("email"), ""), "Company_Id" : ifnull(quote.get("companyId"), ""), "Payment_Terms_Id" : ifnull(quote.get("paymentTermsId"), ""), "Payment_Terms_Name" : ifnull(ifnull(quote.get("paymentTerms"), Map()).get("name"), ""), "Notes_To_Customer" : ifnull(quote.get("notesToCustomer"), ""), "Product_Details" : product_list};
    create_resp = ifnull(zoho.crm.createRecord("Quotes", quote_map), Map());
    if (create_resp.get("code") == "DUPLICATE_DATA")
    {
        record_id = ifnull(ifnull(create_resp.get("details"), Map()).get("id"), "");
        info zoho.crm.updateRecord("Quotes", record_id, quote_map);
    }
}
}