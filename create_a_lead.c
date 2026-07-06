string standalone.create_a_lead()
{
try 
{	
	
	lead_map = {
	  "Company": "InsideOut",
	  "Email": "hamid@gmail.com",
	  "Subform_1": [
		{
		  "Multi_Line_1": "Careful about next line",
		  "Single_Line_1": "this is a single line 1",
		  "Email_1": "ased@gmail.com",
		  "Phone_1": "9563938"
		},
		{
		  "Multi_Line_1": "2nd multi line",
		  "Single_Line_1": "single line 2",
		  "Email_1": "ad@gmail.com",
		  "Phone_1": "7323499"
		}
	  ],	
	  "Industry": null,
	  "Unsubscribed_Mode": null,
	  "Full_Address": "notun thana",
	  "Street": "bakalia rd",
	  "Zip_Code": "4000",
	  "Workdrive_Folder_ID": "23212124124",
	  "easyaddressautocomplete__Latitude": "n/a",
	  "easyaddressautocomplete__Longitude": "n/a",
	  "City": "chattogram",
	  "No_of_Employees": 12,
	  "State": "chattogram",
	  "Country_Picklist": "Bangladesh",
	  "Country": "Bangladesh",
	  "Annual_Revenue": 6000,
	  "Secondary_Email": "hamid2@gmail.com",
	  "Description": "hey this a great opportunity to see different kinds of people here !",
	  "Date_and_Time": "2025-08-13T10:00:00+06:00",
	  "Rating": "Active",
	  "Website": "www.text.com",
	  "Twitter": "hamidd23",
	  "Salutation": null,
	  "First_Name": "Abdul",
	  "Lead_Status": "Contacted",
	  "Full_Name": "Abdul Hamid",
	  "Record_Image": null,
	  "Skype_ID": "none",
	  "Phone": "8189313213",
	  "Create_Folder_Manually": true,
	  "Email_Opt_Out": false,
	  "Designation": "Engineer",
	  "Custom_date_1": "2025-08-12",
	  "Custom_date_2": "2025-08-15",
	  "Unsubscribed_Time": null,
	  "Mobile": "01829236421",
	  "easyonedriveforcrm__One_Drive_Folder_ID_EXT": "4567",
	  "Last_Name": "Hamid",
	  "easysharepointforcrm__Sharepoint_Folder_ID_EXT": "12332",
	  "Locked__s": false,
	  "Lead_Source": "Employee Referral",
	  "easyworkdrivecoreforzohocrm__Workdrive_Folder_ID_EXT": "raw data",
	  "Tag": [],
	  "Fax": "01688882"
	};
	
	
	email = lead_map.get("Email");
// 	searchResp = zoho.crm.searchRecords("Leads", email);
	// ( TEXT module , TEXT criteria , ? NUMBER page , ? NUMBER perPage , ? KEY-VALUE optionalDataMap , ? TEXT connections )
	searchResp = zoho.crm.searchRecords("Leads","(Email:equals:"+email+")",1,100, {"delay": false});
	

	if(searchResp.size() >= 1 ){
		return "email already exist";
	}
	
	//( TEXT module , KEY-VALUE dataMap , ? KEY-VALUE optionalDataMap , ? TEXT connections )
	lead_rsp = zoho.crm.createRecord("Leads",lead_map);
	return {"data":lead_rsp,"error":null,"message":"success"};
}
catch (error)
{
	return {"data":null,"error":error,"message":"something went wrong"};
}
return "ok";
}