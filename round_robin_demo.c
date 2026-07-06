// Function: round_robin_assign
// Trigger: Workflow on Lead Create
// Input: leadId (String)
string round_robin_assign(string leadId)
{
    try
    {
        // ---------- CONFIGURATION (REPLACE USER IDS) ----------
        // Put the exact Zoho User IDs (strings or numbers) here:
        // 5 demo users (for leads 1-10 round robin)
        demoUsers = list();
        demoUsers.add("365239700000000001"); // DemoUser1 (replace)
        demoUsers.add("365239700000000002"); // DemoUser2 (replace)
        demoUsers.add("365239700000000003"); // DemoUser3 (replace)
        demoUsers.add("365239700000000004"); // DemoUser4 (replace)
        demoUsers.add("365239700000000005"); // DemoUser5 (replace)

        // Tanveer and Raihan user ids (replace)
        tanveerId = "365239700000000010"; // Tanveer (replace)
        raihanId  = "365239700000000011"; // Raihan  (replace)

        // Name of the state module you created (custom module)
        stateModule = "Round_Robin_State"; // replace if your module API name differs
        // Field API names assumed: Date__c, Total_Assigned__c, Current_Index__c
        // ----------------------------------------------------------

        // today's date
        today = zoho.currentdate;

        // search for today's state record
        criteria = "(Date__c:equals:" + today + ")";
        stateRecs = zoho.crm.searchRecords(stateModule, criteria);

        stateId = "";
        totalAssigned = 0L;
        currentIndex = 0L;

        if(stateRecs == null || stateRecs.size() == 0)
        {
            // create fresh state record for today
            sMap = Map();
            sMap.put("Date__c", today);
            sMap.put("Total_Assigned__c", 0);
            sMap.put("Current_Index__c", 0);
            createResp = zoho.crm.createRecord(stateModule, sMap);
            // createResp returns map with id
            if(createResp != null && createResp.containKey("id"))
            {
                stateId = createResp.get("id").toString();
            }
            totalAssigned = 0L;
            currentIndex = 0L;
        }
        else
        {
            s = stateRecs.get(0);
            stateId = s.get("id").toString();
            totalAssigned = ifnull(s.get("Total_Assigned__c"), 0).toLong();
            currentIndex = ifnull(s.get("Current_Index__c"), 0).toLong();
        }

        // increment total (this lead will be count number newTotal)
        newTotal = totalAssigned + 1L;

        // determine assignee according to your rules:
        // 1..10 -> round robin across 5 demo users (index uses currentIndex)
        // 11..20 -> alternate Tanveer & Raihan (starting with Tanveer for 11th)
        // >20 -> Tanveer
        assigneeId = "";

        if(newTotal <= 10)
        {
            idx = (currentIndex % demoUsers.size()).toLong();
            assigneeId = demoUsers.get(idx).toString();
            // advance round-robin index
            currentIndex = currentIndex + 1L;
        }
        else if(newTotal <= 20)
        {
            // (newTotal - 11) parity: 0 => Tanveer, 1 => Raihan
            parity = ((newTotal - 11L) % 2L);
            if(parity == 0L)
            {
                assigneeId = tanveerId;
            }
            else
            {
                assigneeId = raihanId;
            }
        }
        else
        {
            assigneeId = tanveerId;
        }

        // Update Lead owner
        leadUpdate = Map();
        ownerMap = Map();
        // Owner sub-map with id generally works in Deluge
        ownerMap.put("id", assigneeId.toLong());
        leadUpdate.put("Owner", ownerMap);

        upResp = zoho.crm.updateRecord("Leads", leadId.toLong(), leadUpdate);
        info "Lead owner update response: " + upResp;

        // Update the state record with new totals and index
        stateUpdate = Map();
        stateUpdate.put("Total_Assigned__c", newTotal);
        // only update Current_Index__c when phase 1 is used; otherwise keep as is
        stateUpdate.put("Current_Index__c", currentIndex);
        stateUpResp = zoho.crm.updateRecord(stateModule, stateId.toLong(), stateUpdate);
        info "State record updated: " + stateUpResp;

        return "assigned_to:" + assigneeId;
    }
    catch (e)
    {
        info "Exception in round_robin_assign: " + e;
        // Optionally notify admin here (email/notification) if desired
        return "error";
    }
}





// new auto user 









// round_robin_assign_simplified
// Trigger: Workflow on Lead Create
// Input: leadId (String)
string round_robin_assign_simplified(string leadId)
{
    // ---------- CONFIG ----------
    demoGroupName = "Demo Users";      // exact group name (case-insensitive)
    tanveerEmail = "";                 // put exact email if you have it, else leave blank
    raihanEmail  = "";                 // put exact email if you have it, else leave blank
    stateModule  = "Round_Robin_State"; // custom module for per-day counter (Date__c, Total_Assigned__c, Current_Index__c)
    rr_size      = 5;                  // desired round-robin size (5)
    connection   = "crm_oauth";        // your Deluge CRM connection name
    maxAttempts  = 5;                  // retry attempts to reduce concurrency races
    sleepMs      = 300;                // base sleep between retries (ms)
    // -----------------------------

    try
    {
        // 0) quick fetch lead
        lead = zoho.crm.getRecordById("Leads", leadId.toLong());
        if(lead == null) return "lead_not_found";

        // If owner already one of our potential assignees, skip (idempotency)
        // We'll build potential list later; for now continue.

        // 1) Find user group id by name (one API call)
        groupsResp = invokeurl
        [
            url : "https://www.zohoapis.com/crm/v2/settings/user_groups?per_page=200"
            type : GET
            connection : connection
        ];
        groupId = "";
        if(groupsResp != null)
        {
            // responses vary; try common keys
            groupsList = groupsResp.get("user_groups");
            if(groupsList == null) groupsList = groupsResp.get("groups");
            if(groupsList == null && groupsResp instanceof List) groupsList = groupsResp;
            if(groupsList != null)
            {
                for each g in groupsList
                {
                    gName = ifnull(g.get("name"), g.get("display_name")).toString();
                    if(gName.toLowerCase() == demoGroupName.toLowerCase())
                    {
                        groupId = ifnull(g.get("id"), g.get("group_id")).toString();
                        break;
                    }
                }
            }
        }
        if(groupId == "") return "demo_group_not_found";

        // 2) Get group members (minimal parsing)
        memResp = invokeurl
        [
            url : "https://www.zohoapis.com/crm/v2/settings/user_groups/" + groupId + "/associated_users"
            type : GET
            connection : connection
        ];
        demoUsers = list();
        if(memResp != null)
        {
            ulist = memResp.get("users");
            if(ulist == null) ulist = memResp.get("associated_users");
            if(ulist == null && memResp instanceof List) ulist = memResp;
            if(ulist != null)
            {
                for each uu in ulist
                {
                    uid = "";
                    if(uu.containKey("id")) uid = uu.get("id").toString();
                    else if(uu.containKey("user_id")) uid = uu.get("user_id").toString();
                    else if(uu.containKey("user") && uu.get("user").containKey("id")) uid = uu.get("user").get("id").toString();
                    if(uid != "") demoUsers.add(uid);
                }
            }
        }
        if(demoUsers.size() == 0) return "no_demo_users_in_group";

        // Use only the first rr_size users (if fewer exist, rr_size lowered)
        if(demoUsers.size() < rr_size) rr_size = demoUsers.size();
        demoUsers = demoUsers.subList(0, rr_size);

        // 3) Find Tanveer & Raihan IDs (prefer exact email, else name substring)
        tanveerId = "";
        raihanId  = "";

        // If emails provided, try search by email using settings/users list
        usersResp = invokeurl
        [
            url : "https://www.zohoapis.com/crm/v2/settings/users?per_page=200"
            type : GET
            connection : connection
        ];
        if(usersResp != null)
        {
            allUsers = usersResp.get("users");
            if(allUsers == null && usersResp instanceof List) allUsers = usersResp;
            if(allUsers == null) allUsers = usersResp.get("data");

            if(allUsers != null)
            {
                for each u in allUsers
                {
                    // email and name keys vary
                    uemail = ifnull(u.get("email"), "");
                    uname  = ifnull(u.get("full_name"), ifnull(u.get("name"), ifnull(u.get("display_name"), ""))).toString();
                    uid    = ifnull(u.get("id"), ifnull(u.get("user_id"), "")).toString();

                    if(tanveerId == "" && tanveerEmail != "" && uemail.toLowerCase() == tanveerEmail.toLowerCase()) tanveerId = uid;
                    if(raihanId  == "" && raihanEmail  != "" && uemail.toLowerCase() == raihanEmail.toLowerCase())  raihanId  = uid;

                    // fallback to name substring if emails not set or not found
                    if(tanveerId == "" && tanveerEmail == "" && uname.toLowerCase().contains("tanveer")) tanveerId = uid;
                    if(raihanId  == "" && raihanEmail  == "" && uname.toLowerCase().contains("raihan"))  raihanId  = uid;

                    if(tanveerId != "" && raihanId != "") break;
                }
            }
        }

        // If still not found, try to detect within demoUsers (min extra calls)
        if((tanveerId == "" || raihanId == "") && demoUsers.size() > 0)
        {
            for each duId in demoUsers
            {
                // fetch minimal user detail
                det = invokeurl
                [
                    url : "https://www.zohoapis.com/crm/v2/settings/users/" + duId
                    type : GET
                    connection : connection
                ];
                udet = null;
                if(det != null)
                {
                    if(det.containKey("users")) udet = det.get("users").get(0);
                    else if(det.containKey("data")) udet = det.get("data").get(0);
                    else udet = det;
                }
                if(udet != null)
                {
                    uname = ifnull(udet.get("full_name"), ifnull(udet.get("name"), ""));
                    uid   = ifnull(udet.get("id"), ifnull(udet.get("user_id"), "")).toString();
                    if(tanveerId == "" && uname.toLowerCase().contains("tanveer")) tanveerId = uid;
                    if(raihanId  == "" && uname.toLowerCase().contains("raihan"))  raihanId  = uid;
                }
                if(tanveerId != "" && raihanId != "") break;
            }
        }

        // final fallback: pick first/second demo users
        if(tanveerId == "") tanveerId = demoUsers.get(0).toString();
        if(raihanId  == "") raihanId  = (demoUsers.size() > 1) ? demoUsers.get(1).toString() : demoUsers.get(0).toString();

        // 4) If lead.Owner already in our candidate pool, do nothing (avoid reassigning)
        ownerId = "";
        if(lead.containKey("Owner") && lead.get("Owner") != null)
        {
            ownerMap = lead.get("Owner");
            if(ownerMap instanceof Map && ownerMap.containKey("id")) ownerId = ownerMap.get("id").toString();
            else ownerId = ownerMap.toString();
        }
        candidates = list();
        candidates.addAll(demoUsers);
        candidates.add(tanveerId);
        candidates.add(raihanId);
        if(ownerId != "" && candidates.contains(ownerId)) return "already_assigned";

        // 5) State record logic with retries (reduce race)
        attempt = 0;
        newTotal = 0L;
        currentIndex = 0L;
        assigneeId = "";

        while(attempt < maxAttempts)
        {
            attempt = attempt + 1;
            // read/create today's state record
            today = zoho.currentdate;
            criteria = "(Date__c:equals:" + today + ")";
            stateRecs = zoho.crm.searchRecords(stateModule, criteria);

            stateId = "";
            totalAssigned = 0L;
            currentIndex = 0L;

            if(stateRecs == null || stateRecs.size() == 0)
            {
                // try create; if concurrent create happens, next loop will find it
                sMap = Map();
                sMap.put("Date__c", today);
                sMap.put("Total_Assigned__c", 0);
                sMap.put("Current_Index__c", 0);
                createResp = zoho.crm.createRecord(stateModule, sMap);
                if(createResp != null && createResp.containKey("id")) stateId = createResp.get("id").toString();
            }
            else
            {
                rec = stateRecs.get(0);
                stateId = rec.get("id").toString();
                totalAssigned = ifnull(rec.get("Total_Assigned__c"), 0).toLong();
                currentIndex = ifnull(rec.get("Current_Index__c"), 0).toLong();
            }

            // compute new total and assignee based on current snapshot
            newTotal = totalAssigned + 1L;

            if(newTotal <= 10L)
            {
                idx = (currentIndex % rr_size).toLong();
                assigneeId = demoUsers.get(idx).toString();
                currentIndex = currentIndex + 1L;
            }
            else if(newTotal <= 20L)
            {
                parity = ((newTotal - 11L) % 2L);
                assigneeId = (parity == 0L) ? tanveerId : raihanId;
            }
            else
            {
                assigneeId = tanveerId;
            }

            // attempt atomic-ish update of state record (best-effort)
            if(stateId != "")
            {
                up = Map();
                up.put("Total_Assigned__c", newTotal);
                up.put("Current_Index__c", currentIndex);
                try
                {
                    updResp = zoho.crm.updateRecord(stateModule, stateId.toLong(), up);
                    // if update succeeded, break and proceed to assign
                    break;
                }
                catch (e)
                {
                    // a concurrent update might have happened — sleep a bit and retry
                    sleep(sleepMs);
                    // small jitter
                    jitter = math.round(math.abs(math.sin(attempt) * 100));
                    sleep(jitter);
                    // continue loop
                }
            }
            else
            {
                // no state id even after create attempt; sleep then retry
                sleep(sleepMs);
            }
        } // end retry loop

        // if we exhausted attempts and assignee not set, fail-safe: assign to Tanveer
        if(assigneeId == "" || assigneeId == null) assigneeId = tanveerId;

        // 6) Update Lead owner
        lup = Map();
        ownerMap2 = Map();
        ownerMap2.put("id", assigneeId.toLong());
        lup.put("Owner", ownerMap2);
        // do the update
        upLeadResp = zoho.crm.updateRecord("Leads", leadId.toLong(), lup);

        return "assigned_to:" + assigneeId + "; state_attempts:" + attempt;
    }
    catch (e)
    {
        info "Exception RR simplified: " + e;
        return "error";
    }
}
