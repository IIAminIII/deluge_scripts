string standalone.test_sheet_creation()
{  
	users = ["","Tanveer",	"Raihan","Rahul","Towmir","Ridwan","Rakib","Shawon","Shezan","Aminul","Siam","Karim121212"];
	end_col = users.size() + 1;
	dates = [
		"29-Oct-2025",
		"23-Oct-2025",
		"20-Oct-2025",
		"9-Oct-2025",
		"9-Nov-2025",
		"27-Jan-2025",
		"19-Sep-2025"
	];
	param_map = Map();
	param_map.put('method', 'workbook.create');
	param_map.put('workbook_name', 'users workbook');
	response =  invokeurl 
	[
	url: "https://sheet.zoho.com/api/v2/create"
	parameters: param_map
	type: POST
	connection: "zoho_sheet"
	];
	resource_id =  ifNull(response.get("resource_id"),"");
	paramMap = Map();
// 	paramMap.put('method', 'table.create');
// 	paramMap.put('worksheet_name', 'Sheet1');
// 	paramMap.put('start_row', 1);
// 	paramMap.put('start_column', 2);
// 	paramMap.put('end_row', 1);
// 	paramMap.put('end_column',end_col);
// 	paramMap.put('contains_header', 'true');
	paramMap.put('method', 'records.columns.insert');
	paramMap.put('worksheet_name', 'Sheet1');
	paramMap.put('column_names', users);
	response =  invokeurl 
	[
		url: "https://sheet.zoho.com/api/v2/"+resource_id
		parameters: paramMap
		type: POST
		connection: "zoho_sheet"
	];
	info response;
	
	
	row_map = Map();
	row_map.put('method', 'worksheet.records.add');
	row_map.put('worksheet_name', 'Sheet1');
	data_list = List();
	
	for each d in dates
    {
		date_map = Map();
		date_map.put("start_column",d);
		data_list.add(date_map);
    }
	row_map.put('json_data', data_list);
	response =  invokeurl 
	[
		url: "https://sheet.zoho.com/api/v2/"+resource_id
		parameters: row_map
		type: POST
		connection: "zoho_sheet"
	];
	info response;
// 	dataMap = Map();
// 	dataMap.put('template', "light1");
// 	dataMap.put('color', "Accent6");

// 	paramMap.put('table_style', dataMap);
// 	paramMap = Map();
// 	paramMap.put('method', 'table.header.rename');
// 	paramMap.put('table_name', 'Table1');
// 	paramMap.put('table_id', 0);

// 	dataList = List();
// 	dataMap1 = Map();
// 	dataMap1.put('old_name',"Column1");
// 	dataMap1.put('new_name',"Email");
// 	dataList.add(dataMap1);

// 	dataMap2 = Map();
// 	dataMap2.put('old_name',"Column2");
// 	dataMap2.put('new_name',"Count");
// 	dataList.add(dataMap2);

// 	paramMap.put('data', dataList);
// 	paramMap = Map();
// 	paramMap.put('method', 'worksheet.records.add');
// 	paramMap.put('worksheet_name', 'Sheet1');
// 	paramMap.put('header_row', 1);

// 	dataList = List();
// 	dataMap1 = Map();
// 	dataMap1.put('A',"Joe");
// 	dataMap1.put('B',"South");
// 	dataMap1.put('C',284);
// 	dataList.add(dataMap1);

// 	dataMap2 = Map();
// 	dataMap2.put('A',"Beth");
// 	dataMap2.put('B',"East");
// 	dataMap2.put('C',290);
// 	dataList.add(dataMap2);

// 	paramMap.put('json_data', dataList);
	
	
	
// 	response =  invokeurl 
// 	[
// 	url: "https://sheet.zoho.com/api/v2/"+resource_id
// 	parameters: paramMap
// 	type: POST
// 	connection: "zoho_sheet"
// 	];
// 	info response;
	header = Map();
	header.put("Accept","application/vnd.api+json");
	param_map = {
	   "data": {
		  "attributes": {
			 "resource_id": resource_id,
			 "shared_type": "everyone",
			 "role_id": "34"
		  },
		  "type": "permissions"
	   }
	};
	response = invokeurl
    [
    	url: "https://www.zohoapis.com/workdrive/api/v1/permissions"
    	type: POST
		parameters: param_map.toString()
		headers : header
    	connection : "zoho_workdrive_conn"
    ];
	data = ifNull(response.get("data"),"");
	link = ifNull(data.get("attributes").get("permalink"),"");
	info link;
	return "success";
	
}
