void automation.cal_scheduling(String crmAPIRequest)
{
crm_api_request = ifnull(crmAPIRequest,Map()).toMap();
body = ifnull(crm_api_request.get("body"),Map()).toMap();
payload = ifnull(body.get("payload"),Map());
client_email = ifnull(ifnull(payload.get("attendees"),List()).get(0).get("email"),"");
client_name = ifnull(ifnull(payload.get("attendees"),List()).get(0).get("name"),"");
appointment_name = ifnull(payload.get("title"),"");
start_time = ifnull(payload.get("startTime"),"");
meeting_link = ifnull(ifnull(payload.get("metadata"),Map()).get("videoCallUrl"),"");
contact_search_resp = ifnull(zoho.crm.searchRecords("Contacts","(Email:equals:" + client_email + ")"),Map());
lead_search_resp = ifnull(zoho.crm.searchRecords("Leads","(Email:equals:" + client_email + ")"),Map());
deal_map = {"Deal_Name":appointment_name,"Start_Date":start_time,"Description":"Meeting Link : " + meeting_link};
appointment_map = {"Appointment_Name":appointment_name,"Appointment_Start_Time":start_time,"Service_Name":{"name":"test","id":"6230848000008247903"},"Owner":"6230848000000459001","Location":"Business Address","Additional_Information":"Meeting Link : " + meeting_link};
if(contact_search_resp.size() > 0)
{
	contact_id = ifnull(contact_search_resp.get(0).get("id"),"");
}
else if(lead_search_resp.size() > 0)
{
	lead_id = ifnull(lead_search_resp.get(0).get("id"),"");
	lead = zoho.crm.getRecordById("Leads",lead_id);
	name = ifnull(lead.get("Last_Name"),"");
	account_name = ifnull(lead.get("Company"),"");
	if(account_name != "")
	{
		account_search_resp = ifnull(zoho.crm.searchRecords("Accounts","(Account_Name:equals:" + account_name + ")"),Map());
		account_id = ifNull(account_search_resp.get(0).get("id"),"");
	}
	contact_map = {"Last_Name":name,"Account_Name":{"id":account_id},"Email":client_email};
	deal_map.put("Account_Name",{"id":account_id});
	contact_resp = ifnull(zoho.crm.createRecord("Contacts",contact_map),Map());
	contact_id = ifNull(contact_resp.get(0).get("id"),"");
}
else
{
	contact_map = {"Last_Name":client_name,"Email":client_email};
	contact_id = ifnull(ifnull(zoho.crm.createRecord("Contacts",contact_map),Map()).get("id"),"");
}
deal_map.put("Contact_Name",{"id":contact_id});
appointment_map.put("Appointment_For",{"module":{"api_name":"Contacts"},"id":contact_id});
param = {"data":{appointment_map}};
info zoho.crm.createRecord("Deals",deal_map);
appointment_resp = invokeurl
[
	url :"https://www.zohoapis.com/crm/v8/Appointments__s"
	type :POST
	parameters:param.toString()
	connection:"crm_module"
];
info appointment_resp;
}