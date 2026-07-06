// fetch all Region_and_States (adjust per_page if needed)
all_regions = list();
page = 1;
per_page = 200;
do
{
    resp = zoho.crm.getRecords("Region_and_States", page, per_page);
    if(resp != null && resp.size() > 0)
    {
        all_regions.addAll(resp);
        page = page + 1;
    }
    else
    {
        page = -1;
    }
} while(page != -1);

// build map: Name -> id
regionMap = Map();
for each r in all_regions
{
    name = r.get("Name");
    if(name != null)
    {
        regionMap.put(name, r.get("id"));
    }
}

// now use regionMap to build updates (same batching as before)
