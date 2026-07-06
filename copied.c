// 1) Fetch invoices (include id)
queryMap = Map();
queryMap.put("select_query", "select id, Territory from Invoices where Quota_Territory.Name is null and Territory is not null and Territory not in ('QFB', 'HOUS', 'MAM', 'lake')");
response = invokeurl
[
    url :"https://www.zohoapis.com/crm/v2/coql"
    type :POST
    parameters: queryMap.toString()
    connection:"crmcoql"
];
info response;
invoices = response.get("data");
if(invoices == null || invoices.isEmpty())
{
    info "No invoices to update";
    return;
}

// 2) Collect unique Territory names
uniqueTerritories = list();
for each inv in invoices
{
    t = inv.get("Territory");
    if(t != null && !uniqueTerritories.contains(t))
    {
        uniqueTerritories.add(t);
    }
}

// 3) Query Region_and_States in one call (build safe quoted list)
quotedList = "";
for each t in uniqueTerritories
{
    // escape single quotes by doubling them for COQL SQL-style
    safe = t.replaceAll("'", "''");
    quotedList = quotedList + "'" + safe + "',";
}
if(quotedList.endsWith(",")) quotedList = quotedList.substring(0, quotedList.length() - 1);

regionMap = Map(); // Name -> id
if(quotedList != "")
{
    regionQuery = "select id, Name from Region_and_States where Name in (" + quotedList + ")";
    qMap = Map();
    qMap.put("select_query", regionQuery);
    regionResp = invokeurl
    [
        url :"https://www.zohoapis.com/crm/v2/coql"
        type :POST
        parameters: qMap.toString()
        connection:"crmcoql"
    ];
    regions = regionResp.get("data");
    if(regions != null)
    {
        for each r in regions
        {
            // ensure key is exactly the Name returned
            regionMap.put(r.get("Name"), r.get("id"));
        }
    }
}

// 4) Build update payload using cached regionMap, batch and bulk update
updates = list();
BATCH_SIZE = 100;
for each inv in invoices
{
    tid = inv.get("Territory");
    if(tid != null && regionMap.get(tid) != null)
    {
        updates.add({"id": inv.get("id"), "Quota_Territory": regionMap.get(tid)});
    }

    if(updates.size() == BATCH_SIZE)
    {
        try
        {
            resp = zoho.crm.bulkUpdate("Invoices", updates);
            info resp;
        }
        catch(e)
        {
            info "Bulk update error: " + e;
        }
        updates = list();
    }
}
// final chunk
if(updates.size() > 0)
{
    try
    {
        resp = zoho.crm.bulkUpdate("Invoices", updates);
        info resp;
    }
    catch(e)
    {
        info "Bulk update error: " + e;
    }
}

info "done";
info "regions mapped: " + regionMap;
