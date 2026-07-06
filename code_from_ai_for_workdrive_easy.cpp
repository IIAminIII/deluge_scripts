void automation.function_easy_workdrive_for_crm(Int deal_id)
{
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
connname = "easyworkdriveforcrm";
org_id_field_name = connname + "__Organization_ID";
api_key_field_name = connname + "__API_KEY";
datacenter_url_field_name = connname + "__Data_Center_URL";
z_api_key_field_name = connname + "__ZAPI_Key";
zuid_field_name = connname + "__ZUID";
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
custom_connection_name = connname + "__zoho__" + "user1@demo4.instawebworks.com.au";
orgid = ifnull(zoho.crm.getOrgVariable(org_id_field_name),"");
apikey = ifnull(zoho.crm.getOrgVariable(api_key_field_name),"");
data_center_url = ifnull(zoho.crm.getOrgVariable(datacenter_url_field_name),"");
headers = {"connname":custom_connection_name,"orgid":orgid,"apikey":apikey,"Accept":"*/*","datacenterurl":data_center_url,"content-type":"application/json"};
base_url = "https://api.easy-pluginz.com/drivemanager/" + connname + "/v3";
ADMIN_API_URL = "https://api.easy-pluginz.com/admin/v2";
SETTING_URL = "https://api.easy-pluginz.com/admin/v2/db/planetscale/clients/settings";
account_parent_folder_id = "r811s983ed03686c349aa9b3200001d228a5a";
parameters = {"settingType":"systemDefined"};
deal = zoho.crm.getRecordById("Deals",deal_id);
deal_name = ifnull(deal.get("Deal_Name"),"");
deal_layout = ifnull(ifnull(deal.get("$layout_id"),Map()).get("name"),"");
deal_stage = ifnull(deal.get("Stage"),"");
account_name = ifnull(ifnull(deal.get("Account_Name"),Map()).get("name"),"");
account_id = ifnull(ifnull(deal.get("Account_Name"),Map()).get("id"),"");
contact_name = ifnull(ifnull(deal.get("Contact_Name"),Map()).get("name"),"");
contact_id = ifnull(ifnull(deal.get("Contact_Name"),Map()).get("id"),"");
account = zoho.crm.getRecordById("Accounts",account_id);
account_folder_id = ifnull(account.get("easyworkdriveforcrm__Workdrive_Folder_ID_EXT"),"");
deals_folder_id = "";
contacts_folder_id = "";
contractual_docs_folder_id = "";
Project_folder_id = "";
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/* Refactored portion starts here — helpers + main flow. The top block above is kept unchanged as requested. */

// Helper: safe invokeurl for GET/POST (bodyMap optional). Returns response map or null.
safeInvoke = function(urlStr, methodType, bodyMap)
{
    try
    {
        if(bodyMap != null)
        {
            return invokeurl
            [
                url : urlStr
                type : methodType
                body : bodyMap.toString()
                headers : headers
            ];
        }
        else
        {
            return invokeurl
            [
                url : urlStr
                type : methodType
                headers : headers
            ];
        }
    }
    catch(e)
    {
        info "safeInvoke error for " + urlStr + " -> " + e;
        return null;
    }
};

// Helper: list children (files/folders) under parent folder. returns List
listChildren = function(parentId)
{
    if(parentId == null || parentId.toString().trim() == "") return List();
    resp = safeInvoke(base_url + "/" + parentId + "/files?sort=name", "GET", null);
    if(resp != null && resp.containKey("data") && resp.get("data") instanceof List) return resp.get("data");
    return List();
};

// Helper: find child id by exact name in a children list
findChildIdByName = function(childrenList, name)
{
    if(childrenList == null || name == null) return "";
    for each ch in childrenList
    {
        if(ifnull(ch.get("name"),"") == name) return ifnull(ch.get("id"),"");
    }
    return "";
};

// Helper: create folder under parent; returns id or ""
createFolderUnder = function(parentId, folderName)
{
    if(parentId == null || parentId.toString().trim() == "" || folderName == null || folderName.trim() == "") return "";
    body = {"name": folderName};
    resp = safeInvoke(base_url + "/" + parentId, "POST", body);
    if(resp != null)
    {
        // common response: { data: [ { id: "..." } ] }
        if(resp.containKey("data") && resp.get("data") instanceof List && resp.get("data").size() > 0) return ifnull(resp.get("data").get(0).get("id"),"");
        if(resp.containKey("id")) return ifnull(resp.get("id"),"");
    }
    return "";
};

// Helper: get or create folder under parent
getOrCreateFolder = function(parentId, folderName)
{
    if(parentId == null || parentId.toString().trim() == "" ) return "";
    children = listChildren(parentId);
    found = findChildIdByName(children, folderName);
    if(found != "") return found;
    return createFolderUnder(parentId, folderName);
};

// Helper: sync attachments, returns response (or null)
syncAttachments = function(moduleName, recordId, folderId)
{
    if(folderId == null || folderId == "" || recordId == null || recordId.toString().trim() == "") return null;
    body = {"recordId": recordId.toString(), "moduleName": moduleName};
    return safeInvoke(base_url + "/" + folderId + "/sync/acctachment", "POST", body);
};

// MAIN flow using helpers (keeps original vars intact when possible)
result = Map();
result.put("account_id", account_id);
result.put("account_name", account_name);

// Ensure account folder exists. If account_folder_id empty, create and update account.
if(account_folder_id == "")
{
    // Attempt to create account folder under parent
    newAcctFolderId = createFolderUnder(account_parent_folder_id, account_name);
    if(newAcctFolderId == "") 
    {
        // fallback: use parent folder
        info "Failed to create account folder for '" + account_name + "'. Using parent folder.";
        account_folder_id = account_parent_folder_id;
    }
    else
    {
        account_folder_id = newAcctFolderId;
        // Update account with folder id (best-effort)
        try
        {
            up = {"easyworkdriveforcrm__Workdrive_Folder_ID_EXT": account_folder_id};
            zoho.crm.updateRecord("Accounts", account_id, up);
        }
        catch(uerr)
        {
            info "Account update failed: " + uerr;
        }

        // Create standard account subfolders
        standardSub = list();
        standardSub.add("Deals");
        standardSub.add("Contacts");
        standardSub.add("Contractual Docs");
        standardSub.add("Project");
        for each sf in standardSub
        {
            fid = createFolderUnder(account_folder_id, sf);
            if(fid != null && fid != "") result.put(sf + "_folder_id", fid);
        }
        // populate local vars from result if present
        deals_folder_id = ifnull(result.get("Deals_folder_id"), "");
        contacts_folder_id = ifnull(result.get("Contacts_folder_id"), "");
        contractual_docs_folder_id = ifnull(result.get("Contractual Docs_folder_id"), "");
        Project_folder_id = ifnull(result.get("Project_folder_id"), "");
    }
}
else
{
    // Account folder already exists => ensure subfolders exist; prefer existing IDs
    children = listChildren(account_folder_id);
    deals_folder_id = findChildIdByName(children, "Deals");
    contacts_folder_id = findChildIdByName(children, "Contacts");
    contractual_docs_folder_id = findChildIdByName(children, "Contractual Docs");
    Project_folder_id = findChildIdByName(children, "Project");

    // Create missing ones
    if(deals_folder_id == "") deals_folder_id = createFolderUnder(account_folder_id, "Deals");
    if(contacts_folder_id == "") contacts_folder_id = createFolderUnder(account_folder_id, "Contacts");
    if(contractual_docs_folder_id == "") contractual_docs_folder_id = createFolderUnder(account_folder_id, "Contractual Docs");
    if(Project_folder_id == "") Project_folder_id = createFolderUnder(account_folder_id, "Project");
}

// Ensure deals_folder_id exists now
if(deals_folder_id == "" || deals_folder_id == null)
{
    // last fallback: create under account folder
    deals_folder_id = createFolderUnder(account_folder_id, "Deals");
}

// DEAL folder creation flow: Layout -> Stage -> DealName
layoutFolderId = getOrCreateFolder(deals_folder_id, deal_layout);
stageFolderId = getOrCreateFolder(layoutFolderId, deal_stage);
dealFolderId = getOrCreateFolder(stageFolderId, deal_name);

// If dealFolderId created, sync deal attachments (best-effort)
if(dealFolderId != null && dealFolderId != "")
{
    syncDealResp = syncAttachments("Deals", deal_id, dealFolderId);
    result.put("deal_folder_id", dealFolderId);
    result.put("deal_sync_response", syncDealResp);
}
else
{
    info "Deal folder not created for deal: " + deal_name;
}

// CONTACT folder creation and attachment sync
if(contact_name != null && contact_name.trim() != "")
{
    if(contacts_folder_id == "" || contacts_folder_id == null) contacts_folder_id = getOrCreateFolder(account_folder_id, "Contacts");
    contactFolderId = getOrCreateFolder(contacts_folder_id, contact_name);
    if(contactFolderId != null && contactFolderId != "")
    {
        syncContactResp = syncAttachments("Contacts", contact_id, contactFolderId);
        result.put("contact_folder_id", contactFolderId);
        result.put("contact_sync_response", syncContactResp);
    }
}

// CONTRACTUAL docs sync (Account-level)
if(contractual_docs_folder_id == "" || contractual_docs_folder_id == null) contractual_docs_folder_id = getOrCreateFolder(account_folder_id, "Contractual Docs");
if(contractual_docs_folder_id != null && contractual_docs_folder_id != "")
{
    syncAccountResp = syncAttachments("Accounts", account_id, contractual_docs_folder_id);
    result.put("contractual_docs_folder_id", contractual_docs_folder_id);
    result.put("account_contract_sync_response", syncAccountResp);
}

// PROJECT folder ensure existence
if(Project_folder_id == "" || Project_folder_id == null) Project_folder_id = getOrCreateFolder(account_folder_id, "Project");
result.put("project_folder_id", Project_folder_id);

// Final info / return
info "easyworkdriveforcrm automation result: " + result;
return result;
}
