// input.recordId should be mapped when you create the button
recordId = input.recordId.toLong();

// 1) get current logged-in email
loginEmail = zoho.loginuserid;

// 2) fetch users and find the id for current user
m = Map();
resp = zoho.crm.invokeConnector("crm.getusers", m);
ownerId = 0;
if(resp != null && resp.get("response") != null)
{
    users = resp.get("response").get("users");
    for each  u in users
    {
        if(u.get("email") == loginEmail)
        {
            ownerId = u.get("id");
            break;
        }
    }
}

// 3) update record owner (if found)
if(ownerId != 0)
{
    upd = Map();
    // option A: set Owner field directly
    upd.put("Owner", ownerId);
    // option B (alternate): upd.put("SMOWNERID", ownerId.toLong());
    response = zoho.crm.updateRecord("Leads", recordId, upd); // replace "Leads" with your module name
    info response;
}
else
{
    info "Owner not found for " + loginEmail;
}
