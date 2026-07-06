string standalone.create_a_deal()
{
try 
{
	deal_map = {"Zip":"4700","Timeframe_to_Complete":"2025-10-11","easysharepointforcrm__Converted_Lead_Sharepoint_Folder_ID_EXT":"268683","Needs_level":"Priority","Subform_2":{{"Multi_Line_1":"this is multiline 2","Single_Line_1":"this single line 2","Email_1":"bbb@gmail.com"}},"Account_WD_Folder_ID":"777","Deal_Name":"Food Supply Chain","URL_1":"www.website.com","URL_2":"www.food.com","Stage":"Qualification","Street":"power house","test_picklist":"(+6:00) Almaty, Dhaka","Workdrive_Folder_ID":"1222654","Leads":{"name":"Hamim","id":"6230848000042829130"},"Lon":"n/a","City":"Cox's Bazar","State":"Chittagong","Type_1":"Professional Services","Country":"Bangladesh","Contact_WD_Folder_ID":"753","Deal_Year":2025,"Description":"Food supply chain management","Expense_cleared":true,"Campaign_Source":{"name":"Test Rayhan","id":"6230848000040742134"},"Attachments":"Documents","Closing_Date":"2025-10-15","Reason_For_Loss__s":null,"Lead_Conversion_Time":null,"Proposal_Notes":"we will make a very good website for you","Expected_Revenue":300,"Overall_Sales_Duration":10,"Account_Name":{"name":"Vanguard","id":"6230848000042829053"},"Budget":"3000","Country_Name_Pick_List":"Bangladesh","easyonedriveforcrm__Converted_Lead_One_Drive_Folder_ID_EXT":"45323","Amount":3000,"Probability":10,"Next_Step":"Make 1000 dollar profit","easyonedriveforcrm__One_Drive_Folder_ID_EXT":"FD3B792E43958BB5!seedfe16cc8f34e1b97c8e99d77301a26","Contact_Name":{"name":"O'Brian Kevin","id":"6230848000042829077"},"Sales_Cycle_Duration":10,"Type":"Existing Business","easysharepointforcrm__Sharepoint_Folder_ID_EXT":"5201210","Locked__s":false,"Lead_Source":"External Referral","easyworkdrivecoreforzohocrm__Workdrive_Folder_ID_EXT":"34634","Linked_Products_WD_Folder_ID":"523320","Lat":"n/a"};
	lead_name = deal_map.get("Zip");
	//( TEXT module , KEY-VALUE dataMap , ? KEY-VALUE optionalDataMap , ? TEXT connections )
	deal_resp = zoho.crm.createRecord("Deals",deal_map);
	return {"data":deal_resp,"error":null,"message":"deal created successfully"};
}
catch (error)
{
	return {"data":null,"error":error,"message":"something went wrong"};
}
return "ok";
}