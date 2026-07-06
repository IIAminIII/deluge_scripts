// Function name: takeOwnershipButtonAction
// Arguments to declare in the editor: recordId (Number) , requestParams (Map)
// If you declare both, the button invocation will pass only the one relevant for that placement.

moduleName = "<MODULE_API_NAME>"; // e.g. "Leads", "Contacts", "Deals"

// Get the logged-in user's id (as string) and convert to long to avoid type errors
loginUserIdStr = zoho.loginuserid;
ownerId = 0L;
try
{
    ownerId = loginUserIdStr.toLong();
}
catch (e)
{
    info "Could not parse zoho.loginuserid: " + loginUserIdStr;
    return "Error: cannot determine current user id.";
}

// Build list of record IDs to update
idsList = list();

if(recordId != null && recordId != "")
{
    // single-record invocation (View Page / Utility Menu mapped to Record ID)
    idsList.add(recordId.toLong());
}
else if(requestParams != null && requestParams.containsKey("ids"))
{
    // mass-action List View -> requestParams contains "ids" as a comma-separated string
    // community docs/examples use: requestParams.get("ids").toList(",")
    idsString = requestParams.get("ids").toString();
    // safe split into list
    idsList = idsString.toList(",");
}
else
{
    return "No record(s) provided to take ownership.";
}

// iterate and update owner
successCount = 0;
failed = map();

for each recIdStr in idsList
{
    try
    {
        rid = recIdStr.toLong();
        updateMap = map();
        // Use numeric owner id (many Zoho examples use numeric Owner value)
        updateMap.put("Owner", ownerId);
        // optional: pass trigger params if you want workflow/blueprint triggers
        resp = zoho.crm.updateRecord(moduleName, rid, updateMap);
        // resp structure: check status or presence of error
        if(resp != null && resp.get("code") != null && resp.get("status") == "error")
        {
            failed.put(rid.toString(), resp);
        }
        else
        {
            successCount = successCount + 1;
        }
    }
    catch (ex)
    {
        failed.put(ifnull(rid.toString(), recIdStr.toString()), ex.toString());
    }
}

// return summary (shown to user in the custom function execution dialog)
result = "Completed. Succeeded: " + successCount.toString() + "; Failed: " + failed.size().toString();
info result;
info failed;
return result;
