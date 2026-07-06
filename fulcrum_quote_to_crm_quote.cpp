void automation.sync_crm_quote_from_fulcrum_quote(String fulcrum_quote_id)
{
    header_map = {"Content-Type" : "application/json", "accept" : "application/json", "Authorization" : "Bearer eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJOYW1lIjoiWm9obyBDUk0iLCJSZXZvY2F0aW9uSWQiOiI0YjhiM2E1Mi1lMjc1LTRkM2EtYTE5YS0wOGM2YmI0MGJjNDUiLCJleHAiOjI4NDAwMzI4MDAsImlzcyI6Im1hcmlldHRhc2hlZXRtZXRhbC5mdWxjcnVtcHJvLmNvbSIsImF1ZCI6Im1hcmlldHRhc2hlZXRtZXRhbCJ9.mIGfN_7meAkT76LvbWbYzISf6Oh8uuuZIUV7LxJv9ks"};
    params = Map();
    fulcrum_quote = invokeurl
        [url:"https://api.fulcrumpro.com/api/quotes/" + fulcrum_quote_id + ""
               type:GET
            headers:header_map];
    fulcrum_line_items = invokeurl
        [url:"https://api.fulcrumpro.com/api/quotes/" + fulcrum_quote_id + "/part-line-items/list"
                  type:POST
            parameters:params.toString()
               headers:header_map];
    info{"fulcrum_line_items" : fulcrum_line_items};
    // CRM Quote
    crm_fulcrum_line_item = Map();
    crm_quotes_resp = zoho.crm.searchRecords("Quotes", "(Fulcrum_Quote_ID:equals:" + fulcrum_quote_id + ")", 1, 10, {"delay" : false});
    if (crm_quotes_resp != null && crm_quotes_resp.size() > 0)
    {
        crm_quote_resp = crm_quotes_resp.get(0);
        crm_quote_id = crm_quote_resp.get("id");
        response = invokeurl
            [url:"https://www.zohoapis.com/crm/v8/Quotes/" + crm_quote_id
                      type:GET
                connection:"seam_crm_conn"];
        crm_quote_resp = ifnull(response.get("data"), List()).get(0);
        info crm_quote_resp;
    for each
        crm_line_item in crm_quote_resp.get("Quoted_Items")
        {
            crm_fulcrum_line_item.put(crm_line_item.get("Line_Item_ID"), crm_line_item.get("id"));
        }
    info crm_fulcrum_line_item;
    }
    if (fulcrum_line_items.size() > 0)
    {
        raw_ids = list();
        id_map = Map();
    for each
        li in fulcrum_line_items
        {
            raw_ids.add(ifnull(li.get("itemId"), ""));
            if (raw_ids.size() == 20)
            {
                coql = {"select_query" : "select Fulcrum_Id, id from Products where Fulcrum_Id in ('" + raw_ids.toString("','") + "')"};
                resp = invokeurl
                    [url:"https://www.zohoapis.com/crm/v8/coql"
                              type:POST
                        parameters:coql.toString()
                        connection:"seam_crm_conn"];
            for each
                r in ifnull(resp.get("data"), list())
                {
                    id_map.put(ifnull(r.get("Fulcrum_Id"), ""), ifnull(r.get("id"), ""));
                }
            raw_ids = List();
            }
        }
    if (raw_ids.size() > 0)
    {
        coql = {"select_query" : "select Fulcrum_Id, id from Products where Fulcrum_Id in ('" + raw_ids.toString("','") + "')"};
        resp = invokeurl
            [url:"https://www.zohoapis.com/crm/v8/coql"
                      type:POST
                parameters:coql.toString()
                connection:"seam_crm_conn"];
        for each
            r in ifnull(resp.get("data"), list())
            {
                id_map.put(ifnull(r.get("Fulcrum_Id"), ""), ifnull(r.get("id"), ""));
            }
    }
    info id_map;
    product_list = list();
    line_item_list = List();
    for each
        item in fulcrum_line_items
        {
            item_fulcrum_id = ifnull(item.get("itemId"), "");
            // info {"item_fulcrum_id": item_fulcrum_id};
            product_crm_id = ifnull(id_map.get(item_fulcrum_id), "");
            crm_line_item_id = ifnull(crm_fulcrum_line_item.get(item_fulcrum_id), "");
            info{"crm_line_item_id" : crm_line_item_id};
            line_item_id = ifnull(item.get("id"), "");
            qty = ifnull(item.get("quantity"), 0);
            price = ifnull(item.get("price"), 0);
            product_map = {"Product_Name" : {"id" : product_crm_id}, "Quantity" : qty, "Discount" : ifnull(item.get("discountAmount"), 0), "Total_After_Discount" : qty, "Net_Total" : ifnull(item.get("preDiscountSubTotal"), 0), "Tax" : 0, "List_Price" : price, "Total" : ifnull(item.get("subTotal"), 0), "Line_Item_ID" : line_item_id, "Description" : ifnull(item.get("description"), ""), "line_tax" : {}};
            info item.get("id");
            if (crm_fulcrum_line_item.get(item.get("id")) != null)
            {
                info crm_fulcrum_line_item.get(item.get("id"));
                product_map.put("id", crm_fulcrum_line_item.get(item.get("id")));
            }
            product_list.add(product_map);
        }
    info product_list;
    }
    fulcrum_customer_id = ifnull(fulcrum_quote.get("customerId"), "");
    account_search = zoho.crm.searchRecords("Accounts", "(Fulcrum_ID:equals:" + fulcrum_customer_id + ")", 1, 10, {"delay" : false});
    account_id = ifnull(ifnull(account_search, list()).get(0).get("id"), "");
    if (account_id != "")
    {
        quoted_date = "";
        if (fulcrum_quote.get("quotedDate") != null)
        {
            quoted_date = fulcrum_quote.get("quotedDate").toString("yyyy-MM-dd'T'HH:mm:ss");
        }
        billing = ifnull(fulcrum_quote.get("billingAddress"), Map());
        shipping0 = ifnull(ifnull(fulcrum_quote.get("shippingAddresses"), list()).get(0), Map());
        currency = ifnull(fulcrum_quote.get("currencyInfo"), Map());
        quote_map = {"Subject" : fulcrum_quote_id, "Account_Name" : {"id" : account_id}, "Raw_JSON" : fulcrum_quote.toString(), "Fulcrum_Quote_ID" : fulcrum_quote_id, "Fulcrum_Customer_ID" : fulcrum_customer_id, "Fulcrum_Number" : ifnull(fulcrum_quote.get("number"), "") + "", "Quoted_Date" : quoted_date, "Status" : ifnull(fulcrum_quote.get("status"), ""), "Currency_ID" : ifnull(currency.get("id"), ""), "Document_Currency_Code" : ifnull(currency.get("documentCurrencyCode"), ""), "Total_In_Primary_Currency" : ifnull(fulcrum_quote.get("totalInPrimaryCurrency").toString(), ""), "Primary_Currency_Code" : ifnull(currency.get("primaryCurrencyCode"), ""), "Exchange_Rate" : ifnull(currency.get("exchangeRate"), 0), "Exchange_Rate_Error" : ifnull(currency.get("exchangeRateError"), ""), "Opportunity" : ifnull(fulcrum_quote.get("opportunity"), ""), "Sales_Person_Id" : ifnull(fulcrum_quote.get("salesPersonId"), ""), "Billing_Name" : ifnull(billing.get("name"), ""), "Billing_Address1" : ifnull(billing.get("address1"), ""), "Billing_Address2" : ifnull(billing.get("address2"), ""), "Billing_Address3" : ifnull(billing.get("address3"), ""), "Billing_City" : ifnull(billing.get("city"), ""), "Billing_State_Province" : ifnull(billing.get("stateProvince"), ""), "Billing_Postal_Code" : ifnull(billing.get("postalCode"), ""), "Billing_Country" : ifnull(billing.get("country"), ""), "Billing_Phone" : ifnull(billing.get("phone"), ""), "Billing_Email" : ifnull(billing.get("email"), ""), "Shipping_Name" : ifnull(shipping0.get("name"), ""), "Shipping_Address1" : ifnull(shipping0.get("address1"), ""), "Shipping_Address2" : ifnull(shipping0.get("address2"), ""), "Shipping_Address3" : ifnull(shipping0.get("address3"), ""), "Shipping_City" : ifnull(shipping0.get("city"), ""), "Shipping_State_Province" : ifnull(shipping0.get("stateProvince"), ""), "Shipping_Postal_Code" : ifnull(shipping0.get("postalCode"), ""), "Shipping_Country" : ifnull(shipping0.get("country"), ""), "Shipping_Phone" : ifnull(shipping0.get("phone"), ""), "Shipping_Email" : ifnull(shipping0.get("email"), ""), "Company_Id" : ifnull(fulcrum_quote.get("companyId"), ""), "Payment_Terms_Id" : ifnull(fulcrum_quote.get("paymentTermsId"), ""), "Payment_Terms_Name" : ifnull(ifnull(fulcrum_quote.get("paymentTerms"), Map()).get("name"), ""), "Notes_To_Customer" : ifnull(fulcrum_quote.get("notesToCustomer"), ""), "Quoted_Items" : product_list};
        info quote_map;
        if (crm_quotes_resp.size() == 0)
        {
            paramsMap = {"data" : quote_map.toList()};
            create_resp = invokeurl
                [url:"https://www.zohoapis.com/crm/v8/Quotes"
                          type:POST
                    parameters:paramsMap.toString()
                    connection:"seam_crm_conn"];
            info{"create_resp" : create_resp};
        }
        else
        {
            record_id = ifnull(ifnull(crm_quotes_resp.get(0), List()).get("id"), "");
            quote_map.put("id", record_id);
            paramsMap = {"data" : quote_map.toList()};
            response = invokeurl
                [url:"https://www.zohoapis.com/crm/v8/Quotes"
                          type:PUT
                    parameters:paramsMap.toString()
                    connection:"seam_crm_conn"];
            info{"Update Response" : response};
        }
    }
}