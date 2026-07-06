// response = zoho.crm.getRecords("Sales_Orders",1,5000);
// count = 0; 
// for each SO in response{
SO = zoho.crm.getRecordById("Invoices",id);
info SO;
territory = SO.get("Territory");
info territory;
queryMap = Map();
queryMap.put("Name",territory);  //unnecessary 
criteria = "(Name:equals:" + territory + ")";
info criteria;
terrResponse = zoho.crm.searchRecords("Region_and_States",criteria);
info terrResponse;
finalTerr = terrResponse.get(0).get("id");
owner = terrResponse.get(0).get("Owner");
info owner;
info finalTerr;
data = {"Quota_Territory":finalTerr};
//  info finalTerr.toLong();
info data;
updateresp = zoho.crm.updateRecord("Invoices",SO.get("id"),data);
info updateresp;
data = {"Owner":owner.get("id")};
info data;
updateresp = zoho.crm.updateRecord("Invoices",SO.get("id"),data);
info updateresp;


//if i need to update single record then i will do this
SO = zoho.crm.getRecordById("Invoices",id);
territory = SO.get("Territory");
query_map = Map();
query_map.put("Name",territory);

terr_response = zoho.crm.searchRecords("Region_and_States","(Name:equals:" + territory + ")");

if(terr_response != null){
    finalTerr = terrResponse.get(0).get("id");
    owner = terrResponse.get(0).get("Owner");
    data = {"Quota_Territory":finalTerr , "Owner":owner.get("id")};
}
updateresp  = zoho.crm.updateRecord("Invoices",SO.get("id"),data);




// bulk records and bulk update 


invoice_list = zoho.crm.getRecords("Invoices",1,200);
query_map = Map(); 
update_list = list();
regions = Map();

region_list = zoho.crm.getRecords("Regions");
for each region in region_list {
    regions.put(region.get("Name") + "",region.get("id"));
}
 
for each invoice in invoice_list {
    territory = invoice.get("Territory");
    if(regions.get(territory) == null){ 
        terr_response = zoho.crm.searchRecords("Regions","(Name:equals:" + territory + ")"); //created a custom module called Regions for testing puposes.

        if(terr_response != null && !terr_response.isEmpty()){ //null checking
            owner = terr_response.get(0).get("Owner"); //getting the owner object 
            update_list.add({"id":invoice.get("id"),"Territory_Quota":terr_response.get(0).get("id"),"Owner" : owner.get("id")}); 
            query_map.put(territory,{  //putting into the map to keep track
                "quota" : terr_response.get(0).get("id"),
                "owner" : terr_response.get(0).get("Owner")
            }); 
        }
    }
    else {
        terr = query_map.get(territory);
        update_list.add({
            "id" : invoice.get("id"),
            "Territory_Quota" : terr.get("id"),
            "Owner" : terr.get("owner")
            });
    }

    if(update_list.size() == 100){
        zoho.crm.bulkUpdate("Invoices",update_list);
        update_list = List();
    }
}

if(update_list.size() > 0){
    zoho.crm.bulkUpdate("Invoices",update_list);
    update_list = List();
}

