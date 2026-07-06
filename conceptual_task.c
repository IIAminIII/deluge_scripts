// ShareTaskToGroupMembers_deluge
// Input: taskId  (string/long)
// NOTE: Replace API/field names where commented


/*
**Workflow A — Share on Create**

- Module: `Tasks`
- Trigger: On Create
- Condition: `Group_Lookup` is not null AND `Is_Group_Task` is false (or blank)
- Action: Call custom function `ShareTaskToGroupMembers` with input param `taskId = ${Tasks.Id}`

**Workflow B — Cascade Close**

- Module: `Tasks`
- Trigger: On Edit — when `Status` changes to `Completed` / `Closed` (whatever your closed status is)
- Condition: `Closure_Synced` is false (or blank) — so system updates do not re-trigger.
- Action: Call custom function `CascadeCloseGroupTasks` with input param `taskId = ${Tasks.Id}`

*/


taskId = input.get("taskId");
if(taskId == null)
{
    info "No taskId provided";
    return "No taskId";
}

task = zoho.crm.getRecordById("Tasks", taskId.toLong());
if(task == null)
{
    info "Task not found: " + taskId;
    return "Task not found";
}

// Prevent recursion from automation-created tasks:
if(task.get("Is_Group_Task") == true)
{
    info "Skipping — task already created by group automation.";
    return "Skipped";
}

// Get the group id from your Task field (this should be the native user_group id)
groupLookup = task.get("Group_Lookup"); // <-- replace with your Task field API name that stores/group id
if(groupLookup == null)
{
    info "No Group_Lookup found on the task.";
    return "No Group specified";
}

// If your Group_Lookup is a lookup record (map with id/name)
groupId = "";
if(groupLookup instanceof Map && groupLookup.containsKey("id"))
{
    groupId = groupLookup.get("id").toString();
}
else
{
    // if the field directly stores id as string/number
    groupId = groupLookup.toString();
}

if(groupId == "")
{
    info "Empty group id";
    return "Empty group id";
}

// ---------- Build function to call the Settings API and return user members ----------
getGroupUsers = function(gid)
{
    usersList = list();
    page = 1;
    per_page = 200; // max
    more = true;

    // Choose one of these two approaches:
    // 1) If you have a stored access_token (fast) -> use Authorization header
    // 2) Or create a Connection in Zoho and call via invokeurl with that connection (recommended)
    //
    // Below I show the generic invokeurl pattern with Authorization header.
    // You must supply a valid access_token (see notes section below on how to obtain/store it).
    //
    // Replace accessTokenVar with your method of fetching access token (org variable, connection, etc.)

    // >>> Replace this with your access token retrieval method <<<
    accessToken = "<PASTE_VALID_ACCESS_TOKEN_OR_CALL_REFRESH_FLOW_HERE>"; // <<--- REPLACE this

    while(more)
    {
        url = "https://www.zohoapis.com/crm/v8/settings/user_groups/" + gid + "/sources?type=users&per_page=" + per_page.toString() + "&page=" + page.toString();

        headers_map = Map();
        headers_map.put("Authorization", "Zoho-oauthtoken " + accessToken);
        headers_map.put("Accept", "application/json");

        // Call the API
        resp = invokeurl
        [
            url : url
            type : GET
            headers : headers_map
            contentType : "application/json"
            connection : ""   // optional: if you created a Connection you can put it here instead of manual token
        ];

        // If resp is null or not OK -> break
        if(resp == null)
        {
            info "No response from user_groups sources endpoint; page: " + page;
            break;
        }

        // Parse sources
        if(resp.containsKey("sources"))
        {
            sources = resp.get("sources");
            for each s in sources
            {
                // For type=users, each source will contain id and name
                if(s.containsKey("id"))
                {
                    usersList.add(s.get("id").toString());
                }
            }
        }

        // check pagination
        if(resp.containsKey("info"))
        {
            infoMap = resp.get("info");
            if(infoMap.containsKey("more_records") && infoMap.get("more_records") == true)
            {
                page = page + 1;
                more = true;
            }
            else
            {
                more = false;
            }
        }
        else
        {
            more = false;
        }
    } // end while

    return usersList;
}; // end getGroupUsers

// fetch members
userIds = getGroupUsers(groupId);
if(userIds == null || userIds.size() == 0)
{
    info "No user members found for group " + groupId;
    return "No members";
}

// Now iterate users and create tasks
for each uid in userIds
{
    try
    {
        // Idempotency check: do we already have a task for this original task + owner?
        criteria = "(Original_Task_ID:equals:" + taskId.toString() + ") and (Owner:equals:" + uid.toString() + ")";
        exist = zoho.crm.searchRecords("Tasks", criteria);
        if(exist != null && exist.size() > 0)
        {
            info "Task already created for user " + uid;
            continue;
        }

        // Build new task record — copy the fields you want
        newTask = Map();
        newTask.put("Subject", task.get("Subject"));
        if(task.containsKey("Description")) newTask.put("Description", task.get("Description"));

        // Due date field — replace "Due_Date" below with your actual API name for Due Date
        if(task.containsKey("Due_Date")) newTask.put("Due_Date", task.get("Due_Date"));

        // copy related lists if needed (What_Id/Who_Id) — replace names if yours differ
        if(task.containsKey("What_Id")) newTask.put("What_Id", task.get("What_Id"));
        if(task.containsKey("Who_Id")) newTask.put("Who_Id", task.get("Who_Id"));

        // Owner (assignee) must be the user id from group
        newTask.put("Owner", uid.toLong());

        // link back to original
        newTask.put("Original_Task_ID", taskId.toString());
        newTask.put("Is_Group_Task", true);
        newTask.put("Closure_Synced", false);

        // copy other picklist / status / priority as needed
        if(task.containsKey("Priority")) newTask.put("Priority", task.get("Priority"));
        if(task.containsKey("Status")) newTask.put("Status", task.get("Status"));

        createResp = zoho.crm.create("Tasks", newTask);
        info "Created task for user " + uid + " => " + createResp;
    }
    catch (e)
    {
        info "Error while creating task for user " + uid + " : " + e;
    }
}

return "Done";



// 2nd function casecade close 
// CascadeCloseGroupTasks
// Input: taskId

taskId = input.get("taskId").toLong();
if(taskId == null)
{
    info "No taskId";
    return "No taskId";
}

task = zoho.crm.getRecordById("Tasks", taskId);
if(task == null)
{
    info "Task not found: " + taskId;
    return "Task not found";
}

// If already synced by system, skip
if(task.get("Closure_Synced") == true)
{
    info "Already synced closure";
    return "Already synced";
}

// Determine source/original task id:
// - If this task has Original_Task_ID then that is the source
// - else this task may be the original, so sourceId = this id
sourceId = null;
if(task.containsKey("Original_Task_ID") && task.get("Original_Task_ID") != null)
{
    sourceId = task.get("Original_Task_ID").toString();
}
else
{
    sourceId = taskId.toString();
}

// Query: tasks where Original_Task_ID == sourceId OR id == sourceId (to include the original)
criteria = "(Original_Task_ID:equals:" + sourceId + ") or (id:equals:" + sourceId + ")";
relatedTasks = zoho.crm.searchRecords("Tasks", criteria);

if(relatedTasks == null || relatedTasks.size() == 0)
{
    info "No related tasks to close for source " + sourceId;
    return "No related tasks";
}

for each rtask in relatedTasks
{
    rid = rtask.get("id").toLong();
    // skip if already closed
    statusVal = rtask.get("Status");
    // change this to your closed status label, e.g. "Completed" or "Closed"
    desiredClosedLabel = "Completed";

    if(statusVal == desiredClosedLabel) 
    {
        info "Already closed: " + rid;
        continue;
    }

    // Prepare update map: set closure guard true THEN set Status
    updateMap = Map();
    updateMap.put("Closure_Synced", true);
    updateMap.put("Status", desiredClosedLabel);
    // optional: set Actual End Date / Completed Date if you have those fields
    // updateMap.put("Completed_Time", zoho.currenttime);

    updateRes = zoho.crm.updateRecord("Tasks", rid, updateMap);
    info "Updated task " + rid + " => " + updateRes;
}

return "Cascade close done";
