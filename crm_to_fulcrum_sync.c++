void automation.crm_to_fulcrum_quote_sync(String crm_quote_id)
{
    response = invokeurl
        [url:"https://www.zohoapis.com/crm/v8/Quotes/" + crm_quote_id
                  type:GET
            connection:"seam_crm_conn"];
    quote = ifnull(response.get("data"), List()).get(0);
    info quote;
    Fulcrum_Quote_ID = ifnull(quote.get("Fulcrum_Quote_ID"), "");
    header_map = {"Content-Type" : "application/json", "accept" : "application/json", "Authorization" : "Bearer eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJOYW1lIjoiWm9obyBDUk0iLCJSZXZvY2F0aW9uSWQiOiI0YjhiM2E1Mi1lMjc1LTRkM2EtYTE5YS0wOGM2YmI0MGJjNDUiLCJleHAiOjI4NDAwMzI4MDAsImlzcyI6Im1hcmlldHRhc2hlZXRtZXRhbC5mdWxjcnVtcHJvLmNvbSIsImF1ZCI6Im1hcmlldHRhc2hlZXRtZXRhbCJ9.mIGfN_7meAkT76LvbWbYzISf6Oh8uuuZIUV7LxJv9ks"};
    params = Map();
    quote_update_map = {"quotedDate" : ifnull(quote.get("Quoted_Date"), ""), "customerId" : ifnull(quote.get("Fulcrum_Customer_ID"), ""), "status" : ifnull(quote.get("Status"), ""), "totalInPrimaryCurrency" : ifnull(quote.get("Total_In_Primary_Currency"), ""), "currencyInfo" : {"id" : ifnull(quote.get("Currency_ID"), ""), "documentCurrencyCode" : ifnull(quote.get("Document_Currency_Code"), ""), "primaryCurrencyCode" : ifnull(quote.get("Primary_Currency_Code"), ""), "exchangeRate" : ifnull(quote.get("Exchange_Rate"), ""), "exchangeRateError" : ifnull(quote.get("Exchange_Rate_Error"), "")}, "opportunity" : ifnull(quote.get("Opportunity"), ""), "notesToCustomer" : ifnull(quote.get("Notes_To_Customer"), "")};
    if (quote.get("Billing_Address1") != "" && quote.get("Billing_City") != null && quote.get("Billing_Postal_Code") != null)
    {
        quote_update_map.put("billingAddress", {"name" : ifnull(quote.get("Billing_Name"), ""), "address1" : ifnull(quote.get("Billing_Address1"), ""), "address2" : ifnull(quote.get("Billing_Address2"), ""), "address3" : ifnull(quote.get("Billing_Address3"), ""), "city" : ifnull(quote.get("Billing_City"), ""), "stateProvince" : ifnull(quote.get("Billing_State_Province"), ""), "postalCode" : ifnull(quote.get("Billing_Postal_Code"), ""), "country" : ifnull(quote.get("Billing_Country"), ""), "email" : ifnull(quote.get("Billing_Email"), ""), "phone" : ifnull(quote.get("Billing_Phone"), "")});
    }
    if (quote.get("Shipping_Address1") != "" && quote.get("Shipping_City") != null && quote.get("Shipping_Postal_Code") != null)
    {
        quote_update_map.put("shippingAddresses", {{"name" : ifnull(quote.get("Shipping_Name"), ""), "address1" : ifnull(quote.get("Shipping_Address1"), ""), "address2" : ifnull(quote.get("Shipping_Address2"), ""), "address3" : ifnull(quote.get("Shipping_Address3"), ""), "city" : ifnull(quote.get("Shipping_City"), ""), "stateProvince" : ifnull(quote.get("Shipping_State_Province"), ""), "postalCode" : ifnull(quote.get("Shipping_Postal_Code"), ""), "country" : ifnull(quote.get("Shipping_Country"), ""), "email" : ifnull(quote.get("Shipping_Email"), ""), "phone" : ifnull(quote.get("Shipping_Phone"), "")}});
    }
    info quote_update_map;
    if (Fulcrum_Quote_ID == "")
    {
        response = invokeurl
            [url:"https://api.fulcrumpro.com/api/quotes"
                      type:POST
                parameters:quote_update_map.toString()
                   headers:header_map];
        fulcrum_quote_id = ifnull(response.get("id"), "");
        zoho.crm.updateRecord("Quotes", crm_quote_id, {"Fulcrum_Quote_ID" : fulcrum_quote_id});
    }
    else
    {
        response = invokeurl
            [url:"https://api.fulcrumpro.com/api/quotes/" + Fulcrum_Quote_ID
                      type:PUT
                parameters:quote_update_map.toString()
                   headers:header_map];
        info response;
    }
    products = ifnull(quote.get("Quoted_Items"), {Map()});
    if (products.size() > 0)
    {
        line_item_list = List();
    for each
        product in products
        {
            item_id = ifnull(ifnull(product.get("Product_Name"), Map()).get("Product_Code"), "").getSuffix("ITEM-").toLowerCase();
            line_item_map = {"itemId" : item_id, "quantity" : ifnull(product.get("Quantity"), 1), "price" : product.get("List_Price"), "description" : ifnull(product.get("Description"), "")};
            if (product.get("Line_Item_ID") != null && Fulcrum_Quote_ID != "")
            {
                item_resp = invokeurl
                    [url:"https://api.fulcrumpro.com/api/quotes/" + Fulcrum_Quote_ID + "/part-line-items/" + product.get("Line_Item_ID")
                              type:PUT
                        parameters:line_item_map.toString()
                           headers:header_map];
                info item_resp;
            }
            else
            {
                line_item_list.add(line_item_map);
            }
        }
    if (line_item_list.size() > 0)
    {
        line_items = {"lineItems" : line_item_list};
        item_resp = invokeurl
            [url:"https://api.fulcrumpro.com/api/quotes/" + fulcrum_quote_id + "/part-line-items/batch"
                      type:POST
                parameters:line_items.toString()
                   headers:header_map];
    }
    info item_resp;
    }
}