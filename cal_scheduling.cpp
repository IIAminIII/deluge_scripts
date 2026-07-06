void automation.cal_scheduling()
{
	//String crmAPIRequest
// crm_api_request = ifnull(crmAPIRequest,Map()).toMap();
// body = ifnull(crm_api_request.get("body"),List()).toList();
// sendmail
// [
// 	from :zoho.adminuserid
// 	to :"aminalislam4223@gmail.com"
// 	subject :"New Meeting Alert"
// 	message :body
// ]
body = {"triggerEvent":"BOOKING_CREATED","createdAt":"2025-11-18T05:25:47.129Z","payload":{"bookerUrl":"https://cal.com","title":"Test meeting between Aminul Islam and Khaled","startTime":"2025-11-27T04:15:00Z","endTime":"2025-11-27T04:30:00Z","additionalNotes":"This is local","type":"test-meeting","description":"_A quick response_","eventTypeId":3934078,"hideCalendarNotes":false,"hideCalendarEventDetails":false,"hideOrganizerEmail":false,"schedulingType":null,"seatsPerTimeSlot":null,"seatsShowAttendees":true,"seatsShowAvailabilityCount":true,"customReplyToEmail":null,"disableRescheduling":false,"disableCancelling":false,"organizer":{"id":1927829,"name":"Aminul Islam","email":"aminalislam4223@gmail.com","username":"aminul-islam-49cssh","timeZone":"Asia/Dhaka","language":{"locale":"en"},"timeFormat":"h:mma","utcOffset":360},"attendees":{{"email":"Khaled@gmail.com","name":"Khaled","firstName":"","lastName":"","timeZone":"Asia/Dhaka","language":{"locale":"en"},"utcOffset":360}},"customInputs":{},"responses":{"name":{"label":"your_name","value":"Khaled","isHidden":false},"email":{"label":"email_address","value":"Khaled@gmail.com","isHidden":false},"attendeePhoneNumber":{"label":"phone_number","isHidden":true},"location":{"label":"location","value":{"value":"integrations:google:meet","optionValue":""},"isHidden":false},"title":{"label":"what_is_this_meeting_about","isHidden":true},"notes":{"label":"additional_notes","value":"This is local","isHidden":false},"guests":{"label":"additional_guests","value":{},"isHidden":false},"rescheduleReason":{"label":"reason_for_reschedule","isHidden":false}},"userFieldsResponses":{},"location":"integrations:google:meet","destinationCalendar":{{"id":963805,"integration":"google_calendar","externalId":"aminalislam4223@gmail.com","primaryEmail":"aminalislam4223@gmail.com","userId":1927829,"eventTypeId":null,"credentialId":1531566,"createdAt":"2025-11-18T03:18:26.374Z","updatedAt":"2025-11-18T03:18:26.374Z","delegationCredentialId":null,"domainWideDelegationCredentialId":null}},"iCalUID":"c75mq2dntDkwgM5nLf888i@Cal.com","iCalSequence":0,"requiresConfirmation":false,"oneTimePassword":null,"uid":"c75mq2dntDkwgM5nLf888i","conferenceData":{"createRequest":{"requestId":"8a0ce172-f69a-51b5-8481-93feb73d58e2"}},"appsStatus":{{"appName":"google-calendar","type":"google_calendar","success":1,"failures":0,"errors":{},"warnings":{}},{"appName":"Google Meet","type":"conferencing","success":1,"failures":0,"errors":{}}},"eventTitle":"Test meeting","eventDescription":"_A quick response_","price":0,"currency":"usd","length":15,"bookingId":12876825,"metadata":{"videoCallUrl":"https://meet.google.com/jny-wkby-daf"},"status":"ACCEPTED"}};
payload = ifnull(body.get("payload"),Map());
info payload;
client_email = ifnull(ifnull(payload.get("attendees"),List()).get(0).get("email"),"");
client_name = ifnull(ifnull(payload.get("attendees"),List()).get(0).get("name"),"");
appointment_name = ifnull(payload.get("title"),"");
start_time = ifnull(payload.get("startTime"),"");
meeting_link = ifnull(ifnull(payload.get("metadata"),Map()).get("videoCallUrl"),"");
contact_search_resp = ifnull(zoho.crm.searchRecords("Contacts","(Email:equals:" + client_email + ")"),Map());
lead_search_resp = ifnull(zoho.crm.searchRecords("Leads","(Email:equals:" + client_email + ")"),Map());
deal_map = {
	"Deal_Name" : appointment_name,
	"Start_Date" : start_time,
	"Description" : "Meeting Link" + meeting_link
};
appointment_map = {
	"Appointment_Name" : appointment_name,
	"Appointment_Start_Time" : start_time,
	"Service_Name": {
		"name": "test",
		"id" : "6230848000008247903"
     },
	 "Owner" : "6230848000000459001",
	 "Location" : "Business Address",
	"Additional_Information" : "Meeting Link : " + meeting_link
};
if(contact_search_resp.size() > 0)
{
	contact_id = ifnull(contact_search_resp.get(0).get("id"),"");
}
else if(lead_search_resp.size() > 0)
{
	lead_id = ifnull(lead_search_resp.get(0).get("id"),"");
	lead = ifnull(zoho.crm.getRecordById("Leads",lead_id),Map());
	name = ifnull(lead.get("Last_Name"),"");
	account_name = ifnull(lead.get("Company"),"");
	if(account_name != "")
	{
		account_search_resp = ifnull(zoho.crm.searchRecords("Accounts","(Account_Name:equals:" + account_name + ")"),Map());
		account_id = ifNull(account_search_resp.get(0).get("id"),"");
	}
	contact_map = {
		"Last_Name" : name,
		"Account_Name": {
			"id" : account_id
		},
		"Email" : client_email
	};
	contact_resp = ifnull(zoho.crm.createRecord("Contacts", contact_map),map());
	contact_id = ifNull(contact_resp.get(0).get("id"),"");
}
else {
	contact_map = {
		"Last_Name" : client_name,
		"Email" : client_email
	};
	contact_resp = ifnull(zoho.crm.createRecord("Contacts", contact_map),map());
	contact_id = ifnull(contact_resp.get(0).get("id"),"");
}
deal_map.put("Contact_Name",{"id" : contact_id});
appointment_map.put("Appointment_For",{"module": {"api_name": "Contacts"},"id":contact_id});
info appointment_map;
param = {"data":[appointment_map]};
info zoho.crm.createRecord("Deals", deal_map);
	appointment_resp = invokeurl
    [
    	url: "https://www.zohoapis.com/crm/v8/Appointments__s"
    	type: POST
		parameters : param.toString()
    	connection: "crm_module"
    ];
	info appointment_resp;

}