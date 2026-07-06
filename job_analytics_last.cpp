void schedule.monthly_report_on_sale()
{
paramMap = Map();
paramMap.put('method','range.content.clear');
paramMap.put('worksheet_name','Sheet1');
paramMap.put('start_row',1);
paramMap.put('start_column',1);
paramMap.put('end_row',200);
paramMap.put('end_column',200);
resourceId = "crnylf5a0151a64544b95aaf9fa3efa0e7dbf";
response = invokeurl
[
	url :"https://sheet.zoho.com/api/v2/" + resourceId
	type :POST
	parameters:paramMap
	connection:"sheet_connection"
];
deals_list = zoho.crm.getRecords("Deals",1,200,{"cvid":"6279534000043856024"});
deals_list.addAll(zoho.crm.getRecords("Deals",2,200,{"cvid":"6279534000043856024"}));
looped_list = ".".leftPad(today.getMonth()).toList(" ");
month_names_map = {"1":"January","2":"February","3":"March","4":"April","5":"May","6":"June","7":"July","8":"August","9":"September","10":"October","11":"November","12":"December"};
count = 0;
rows_map = Map();
for each  line in looped_list
{
	count = count + 1;
	month_name = month_names_map.get(count.toString());
	rows_map.put(month_name,{"header_row_added":false,"total_row_added":false});
}
STARTING_ROW = 3;
// sort the deals list
unsortedKeys = List();
unsortedKeyValueData = Map();
sortedDealsList = List();
//Go through each item in the list
for each  item in deals_list
{
	//Get the value to sort with and add unique value on the end
	sortingValue = item.get("Date_Signed") + "_" + item.get("id");
	//Add the sorting value to a list
	unsortedKeys.add(sortingValue);
	//Add the sorting value to the unsorted key value map as the key & the item data as the value
	unsortedKeyValueData.put(sortingValue,item);
}
//Sort the keys
sortedKeys = unsortedKeys.sort(true);
//Compile the sorted list in order by going through each key and adding them to a new list.
for each  key in sortedKeys
{
	sortedDealsList.add(unsortedKeyValueData.get(key));
}
// now start the process
Current_month = "January";
// monthly variables
monthly_amount_sold = 0;
monthly_total_expense = 0;
monthly_profit = 0;
monthly_multiply = 0;
monthly_count = 0;
// yearly variables
yearly_amount_sold = 0;
yearly_total_expense = 0;
yearly_profit = 0;
yearly_multiply = 0;
for each  record in sortedDealsList
{
	Date_Signed = record.get("Date_Signed");
	month_name = month_names_map.get(Date_Signed.toDate().getMonth().toString());
	Month_map = ifnull(rows_map.get(month_name),Map());
	dataList = ifnull(Month_map.get("data"),List());
	month_change_flag = false;
	total_row_added = Month_map.get("total_row_added");
	if(month_name != Current_month && total_row_added == false)
	{
		month_change_flag = true;
	}
	// now the monthly total row
	if(month_change_flag)
	{
		// generate the total row
		monthly_total_row = {"row_index":STARTING_ROW,"row_details":{{"column_index":3,"content":"Total"},{"column_index":4,"content":"$" + monthly_amount_sold.round(2)},{"column_index":5,"content":"$" + monthly_total_expense.round(2)},{"column_index":6,"content":"$" + monthly_profit.round(2)},{"column_index":7,"content":(monthly_multiply / monthly_count).round(2)}}};
		last_Month_map = rows_map.get(Current_month);
		last_month_dataList = ifnull(last_Month_map.get("data"),List());
		last_month_dataList.add(monthly_total_row);
		STARTING_ROW = STARTING_ROW + 5;
		Current_month = month_name;
		last_Month_map.put("total_row_added",true);
		// add the yearly amounts
		yearly_amount_sold = yearly_amount_sold + monthly_amount_sold;
		yearly_total_expense = yearly_total_expense + monthly_total_expense;
		yearly_profit = yearly_profit + monthly_profit;
		yearly_multiply = yearly_multiply + monthly_multiply;
		// now monthlies become 0
		monthly_amount_sold = 0;
		monthly_total_expense = 0;
		monthly_profit = 0;
		monthly_multiply = 0;
		monthly_count = 0;
	}
	header_row_added = ifnull(Month_map.get("header_row_added"),false);
	if(!header_row_added)
	{
		Month_map.put("header_row_added",true);
		// add the header row for the month
		if(month_name != "January")
		{
			STARTING_ROW = STARTING_ROW + 2;
		}
		header_row = {"row_index":STARTING_ROW,"row_details":{{"column_index":2,"content":month_name},{"column_index":3,"content":"Name"},{"column_index":4,"content":"Amount Sold"},{"column_index":5,"content":"Total expenses"},{"column_index":6,"content":"Profit"},{"column_index":7,"content":"Multiply"}}};
		dataList.add(header_row);
		STARTING_ROW = STARTING_ROW + 1;
	}
	// now only body row
	record_amount = ifnull(record.get("Total_Amount_Sold_Original_Job_Change_Orders"),0);
	record_expense = ifnull(record.get("Total_Job_Expenses_WES"),0);
	record_multiply = 0;
	if(record_expense == 0)
	{
		record_multiply = 0;
	}
	else
	{
		record_multiply = (ifnull(record.get("Total_Amount_Sold_Original_Job_Change_Orders"),0) / ifnull(record.get("Total_Job_Expenses_WES"),0)).round(2);
	}
	monthly_amount_sold = monthly_amount_sold + ifnull(record.get("Total_Amount_Sold_Original_Job_Change_Orders"),0);
	monthly_total_expense = monthly_total_expense + ifnull(record.get("Total_Job_Expenses_WES"),0);
	monthly_profit = monthly_profit + ifnull(record.get("Total_Amount_Sold_Original_Job_Change_Orders"),0) - ifnull(record.get("Total_Job_Expenses_WES"),0);
	monthly_multiply = monthly_multiply + record_multiply;
	monthly_count = monthly_count + 1;
	body_row = {"row_index":STARTING_ROW,"row_details":{{"column_index":3,"content":ifnull(ifnull(record.get("Contact_Name"),Map()).get("name"),"")},{"column_index":4,"content":"$" + ifnull(record.get("Total_Amount_Sold_Original_Job_Change_Orders"),0).round(2)},{"column_index":5,"content":"$" + ifnull(record.get("Total_Job_Expenses_WES"),0).round(2)},{"column_index":6,"content":"$" + (ifnull(record.get("Total_Amount_Sold_Original_Job_Change_Orders"),0) - ifnull(record.get("Total_Job_Expenses_WES"),0)).round(2)},{"column_index":7,"content":record_multiply}}};
	STARTING_ROW = STARTING_ROW + 1;
	dataList.add(body_row);
	Month_map.put("data",dataList);
	rows_map.put(month_name,Month_map);
}
dataList.add({"row_index":STARTING_ROW,"row_details":{{"column_index":3,"content":"Total"},{"column_index":4,"content":"$" + monthly_amount_sold.round(2)},{"column_index":5,"content":"$" + monthly_total_expense.round(2)},{"column_index":6,"content":"$" + monthly_profit.round(2)},{"column_index":7,"content":"$" + (monthly_multiply / monthly_count).round(2)}}});
STARTING_ROW = STARTING_ROW + 2;
// now time to add the totals section
final_total_map = {"data":{{"row_index":STARTING_ROW,"row_details":{{"column_index":2,"content":"Total"}}},{"row_index":STARTING_ROW + 1,"row_details":{{"column_index":3,"content":" Amount Sold "},{"column_index":4,"content":" Total expenses "},{"column_index":5,"content":" Profit "},{"column_index":6,"content":" Multiply "}}},{"row_index":STARTING_ROW + 2,"row_details":{{"column_index":3,"content":"$" + yearly_amount_sold.round(2)},{"column_index":4,"content":"$" + yearly_total_expense.round(2)},{"column_index":5,"content":"$" + yearly_profit.round(2)},{"column_index":6,"content":yearly_multiply / now.getMonth()}}}}};
rows_map.put("Total",final_total_map);
final_datalist = List();
for each  key in rows_map.keys()
{
	data_map = rows_map.get(key);
	data = data_map.get("data");
	for each  block in data
	{
		row_num = block.get("row_index");
		columns_list = block.get("row_details");
		for each  column in columns_list
		{
			col_num = column.get("column_index");
			content = column.get("content");
			final_datalist.add({"worksheet_id":"0#","row":row_num,"column":col_num,"content":content});
			if(final_datalist.size() == 50)
			{
				paramMap = Map();
				paramMap.put('method','cells.content.set');
				paramMap.put('worksheet_name','Sheet1');
				paramMap.put('data',final_datalist);
				resourceId = "crnylf5a0151a64544b95aaf9fa3efa0e7dbf";
				response = invokeurl
				[
					url :"https://sheet.zoho.com/api/v2/" + resourceId
					type :POST
					parameters:paramMap
					connection:"sheet_connection"
				];
				final_datalist = List();
			}
		}
	}
}
if(final_datalist.size() > 0)
{
	paramMap = Map();
	paramMap.put('method','cells.content.set');
	paramMap.put('worksheet_name','Sheet1');
	paramMap.put('data',final_datalist);
	resourceId = "crnylf5a0151a64544b95aaf9fa3efa0e7dbf";
	response = invokeurl
	[
		url :"https://sheet.zoho.com/api/v2/" + resourceId
		type :POST
		parameters:paramMap
		connection:"sheet_connection"
	];
	// download the workbook
	paramMap = Map();
	paramMap.put('method','workbook.download');
	paramMap.put('format','xlsx');
	paramMap.put('worksheet_name','Sheet1');
	file = invokeurl
	[
		url :"https://sheet.zoho.com/api/v2/download/" + resourceId
		type :POST
		parameters:paramMap
		connection:"sheet_connection"
	];
	file.setParamName("file");
	newLine = "<br/>";
	email_message = "Hi Joe," + newLine + newLine + "The monthly report has been generated." + newLine + newLine + "Below you will find an attachment of an Excel sheet based on the report." + newLine + newLine + "Best Regards," + newLine + "Everlasting Remodel.";
	// 	send the mail 
	// 	sendmail
	// 	[
	// 		from :zoho.adminuserid
	// 		to :"joe@everlastingremodel.com,Dani@everlastingremodel.com"
	// 		subject :"Monthly report generated - Check out the Overview attachment"
	// 		message :email_message
	// 		Attachments :file:file
	// 	]
}
}