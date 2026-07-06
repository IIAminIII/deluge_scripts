<Response> = zoho.crm.getRecords("users", <page Long>, <perPage Long>, <userTypeMap map>);


// Fetch all the active users associated with an extension or vertical solution
response = zoho.crm.getRecords("users",1,200,{"type":"ActiveUsers"});
info response;


// If in the above script, an empty map is passed for the variable userTypeMap, then all users will be fetched.

userTypeMap = Map();
response = zoho.crm.invokeConnector("crm.getusers",userTypeMap);