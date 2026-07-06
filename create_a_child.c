string standalone.create_a_child()
{
	child_map = {
	  "Email": "amin@gmail.com",
	  "Marital_Status": "Unmarried",
	  "Income": 5000,
	  "Chronic_Disease": true,
	  "Gender": "Male",
	  "Name": "Amin",
	  "Record_Image": null,
	  "House_No": "29",
	  "Unsubscribed_Mode": null,
	  "Education": [
		{
		  "Exam_Name": "BSC",
		  "Board": "Chattogram",
		  "Dept_Name": "CSE",
		  "CGPA": 3.58,
		  "id": "6230848000042446202"
		}
	  ],
	  "Father_Name": {
		"name": "Kevin",
		"id": "6230848000042450756"
	  },
	  "Street": "bakalia access road",
	  "National_ID": "NID-BD6",
	  "Division": "Chattogram",
	  "Mother_Name": {
		"name": "Samira",
		"id": "6230848000042450769"
	  },
	  "Step_Mothers_2": [
	  	{
			"Step_Mothers_2" : {
				"name" : "Amaira",
				"id" : "6230848000042829431"
			}
	  	}
	  ],
	  "Experiences": [
		{
		  "Designation": "SWE",
		  "Work_duration": "3 year",
		  "Company_website": "www.google.com",
		  "Start_date": "2021-01-03",
		  "Job_Description": "provided assistance with many things",
		  "Company_Name": "Google",
		  "End_date": "2024-11-29"
		}
	  ],
	  "Contact_No": "187382644",
	  "Religion": "Islam",
	  "Date_Of_Birth": "2000-03-25",
	  "Nationality": [
		"Bangladeshi",
		"American"
	  ],
	  "About": "Assalamualaikum",
	  "Country": "Bangladesh",
	  "Tag": [],
	  "District": "Chattogram city"
	};
	
	info {"child_map" : child_map};
	email = child_map.get("Email");
	
// 	( TEXT module , TEXT criteria , ? NUMBER page , ? NUMBER perPage , ? KEY-VALUE optionalDataMap , ? TEXT connections )
	searchMap = zoho.crm.searchRecords("Children","(Email:equals:"+email+")");
	
	
	if(searchMap.size() >= 1){
		return {"data" : null,"error" : "error","message":"Email already exist!"};
	}
	//( TEXT module , KEY-VALUE dataMap , ? KEY-VALUE optionalDataMap , ? TEXT connections )
	child_resp = zoho.crm.createRecord("Children", child_map);
	
	
	
	return {"data" : child_resp,"error":null,"message" : "success"};
	
	
}