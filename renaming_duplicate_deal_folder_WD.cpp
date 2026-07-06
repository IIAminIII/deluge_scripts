void automation.renaming_duplicate_deal_folder()
{
    headers = Map();
    headers.put("Accept", "application/vnd.api+json");
    team_id = "ekjl1ea18f2d51bea45d19fa6f107a20b967d";
    deal_id = "7043653000003500200";
    deal = zoho.crm.getRecordById("Deals", deal_id);
    deal_name = ifnull(deal.get("Deal_Name"), "");
    deal_folder_id = ifnull(deal.get("easyworkdriveforcrm__Workdrive_Folder_ID_EXT"), "");
    if (deal_folder_id != "")
    {
        deal_resp = invokeurl
            [url:"https://www.zohoapis.com/workdrive/api/v1/files/" + deal_folder_id
                      type:GET
                   headers:headers
                connection:"workdrive_conn"];
        if (deal_resp != null)
        {
            parent_folder_id = ifnull(ifnull(deal_resp.get("data").get("attributes"), Map()).get("parent_id"), "");
            info parent_folder_id;
            search_rsp = invokeurl
                [url:"https://www.zohoapis.com/workdrive/api/v1/teams/" + team_id + "/records?search%5Bname%5D=" + deal_name + "&filter%5BparentId%5D=" + parent_folder_id + "&page%5Blimit%5D=50&page%5Boffset%5D=0"
                          type:GET
                       headers:headers
                    connection:"workdrive_conn"];
            info search_rsp;
            if (search_rsp != null)
            {
                deal_folders = ifnull(search_rsp.get("data"), List());
                delete_folder_list = List();
            for each
                d_folder in deal_folders
                {
                    folder_id = ifnull(d_folder.get("id"), "");
                    folder_name = ifnull(ifnull(d_folder.get("attributes"), map()).get("name"), "");
                    if (folder_id != deal_folder_id && folder_name != deal_name)
                    {
                        delete_folder_map = {
                            "attributes" : {
                                "status" : "51"
                            },
                            "id" : folder_id,
                            "type" : "files"
                        };
                        delete_folder_list.add(delete_folder_map);
                    }
                }
            if (delete_folder_list.size() > 0)
            {
                body = map();
                body.put("data", delete_folder_list);
                del_resp = invokeurl
                    [url:"https://www.zohoapis.com/workdrive/api/v1/files"
                              type:PATCH
                        parameters:body.toString()
                           headers:headers
                        connection:"workdrive_conn"];
                info del_resp;
            }
            rename_folder_map = {
                "attributes" : {
                    "name" : deal_name
                },
                "type" : "files"
            };
            rename_body = map();
            rename_body.put("data", rename_folder_map);
            update_resp = invokeurl
                [url:"https://www.zohoapis.com/workdrive/api/v1/files/" + deal_folder_id
                          type:PATCH
                    parameters:rename_body.toString()
                       headers:headers
                    connection:"workdrive_conn"];
            info update_resp;
            }
        }
    }
}