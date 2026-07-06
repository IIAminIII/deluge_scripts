string standalone.upsert_a_record_using_rest_api()
{ 
	
	query_map = {
		"data" : [
					{
					"Email":"rafiul@gmail.com",
					"Marital_Status":"Unmarried",
					"Income":6000,
					"Chronic_Disease":true,
					"Gender":"Male",
					"Name":"rafiul rafi",
					"Record_Image":null,
					"House_No":"29",
					"Unsubscribed_Mode":null,
					"Education":{
						{
							"Exam_Name":"SSC",
							"Board":"Chattogram",
							"Dept_Name":"Science",
							"CGPA":4.58
						}
					},
					"Father_Name":{
						"name":"Kevin",
						"id":"6230848000042450756"
					},
					"Street":"Chawkbazar",
					"National_ID":"NID-BD6",
					"Division":"Chattogram",
					"Mother_Name":{
						"name":"Samira",
						"id":"6230848000042450769"
					},
					"Step_Mothers_2":{
						{
							"Step_Mothers_2":
							{
								"name":"Amaira",
								"id":"6230848000042829431"
							}
						}
					},
					"Experiences":{
						{
							"Designation":"SWE",
							"Work_duration":"3 year",
							"Company_website":"www.amazon.com",
							"Start_date":"2021-01-03",
							"Job_Description":"provided assistance with many things",
							"Company_Name":"Amazon",
							"End_date":"2024-11-29"	
							}
					},
					"Contact_No":"0187382644",
					"Religion":"Islam",
					"Date_Of_Birth":"2000-03-25",
					"Nationality":{"Bangladeshi","American"},
					"About":"Assalamualaikum",
					"Country":"Bangladesh",
					"Tag":{},
					"District":"Chattogram city"
				}
		],
		"duplicate_check_fields": [
        "Email",
        "Mobile"
    	]
	};
	record = invokeurl
    [
    	url: "https://www.zohoapis.com/crm/v8/Children/upsert"
    	type: POST
    	body:query_map.toString()
    	connection:"crm_module"
    ];
	info record;
	return "success";
}