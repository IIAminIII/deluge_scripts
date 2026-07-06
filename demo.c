/* 
  Company: Insta Web Works Pty Ltd., Australia 
  Author: Insta Web Works 
  Function Name: Update Invoice Territory Quota 
  Versiion: 2 
  Client ID: 0fx6e4a8ebdd7612048b781c9913ff2e08e61 
  Function ID: 0fx6e36f1cca6e1e944ec94dab5413b68dbcd 
  Time: 2022-02-06 20:58:42 
  For any modification please contact admin@instawebworks.com.au 
*/ 

 
queryMap = Map(); 
queryMap.put("select_query", "select Territory, Quota_Territory.Name from Invoices where Quota_Territory.Name is null and Territory not in ('QFB', 'HOUS', 'MAM', 'lake') "); 
response = invokeurl 
[ 
    url :"https://www.zohoapis.com/crm/v2/coql" 
    type :POST 
    parameters: queryMap.toString() 
    connection:"crmcoql" 
]; 
info response; 
invoices = response.get("data"); 
quota_map = Map(); 
update_list = list(); 
for each  invoice in invoices 
{ 
    Territory = invoice.get("Territory"); 
    if(quota_map.get(Territory) == null) 
    { 
        quota_territory = 
        zoho.crm.searchRecords("Region_and_States","(Name:equals:" + Territory + ")"); 
        if(quota_territory != null && !quota_territory.isEmpty()) 
        { 
            update_list.add({"id":invoice.get("id"),"Quota_Territory":quota_territory.get("0").get("id")}); 
            quota_map.put(Territory,quota_territory.get("0").get("id")); 
        } 
    } 
    else { 
        update_list.add({"id":invoice.get("id"),"Quota_Territory":quota_map.get(Territory)}); 
    } 
    if(update_list.size() == 100) 
    { 
        info zoho.crm.bulkUpdate("Invoices",update_list); 
        update_list = list(); 
    } 
} 
if(update_list.size() > 0) 
{ 
    info zoho.crm.bulkUpdate("Invoices",update_list); 
} 
info update_list; 
info quota_map; 