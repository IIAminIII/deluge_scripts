sheet_data_list = List();
sheet_data = "";
//-- getting year from data map
for each  year in final_map.keys()
{
	// 	info year;
	month_final_map = final_map.get(year);
	yearly_final_amount_sold = 0;
	yearly_final_total_expense = 0;
	yearly_final_profit = 0;
	yearly_final_multiply = 0;
	final_multiply = 0;
	month_count = 0;
	for each  month in month_final_map.keys()
	{
		// 		info month;
		data_list = month_final_map.get(month);
		monthly_total_expenses = 0;
		monthly_total_amount_sold = 0;
		monthly_total_profit = 0;
		total_multiply = 0;
		monthly_total_multiply = 0; 
		month_count = month_count + 1;
		for each  data in data_list
		{
			name = data.get("name");
			amount_sold = data.get("Amount Sold");
			total_expenses = data.get("Total Expenses");
			profit = data.get("Profit");
			multiply = data.get("Multiply");
			//info multiply;
			monthly_total_amount_sold = monthly_total_amount_sold + amount_sold;
			// 			info monthly_total_amount_sold
			monthly_total_expenses = monthly_total_expenses + total_expenses;
			// 			info monthly_total_expenses
			monthly_total_profit = monthly_total_profit + profit;
			// 			info monthly_total_profit
			total_multiply = total_multiply + multiply;
			// 			info total_multiply
			sheet_data = sheet_data + new_line + ',"' + name + '","' + standalone.curr_formatter(amount_sold) + '","' + standalone.curr_formatter(total_expenses) + '","' + standalone.curr_formatter(profit) + '",' + multiply;
		}
		monthly_total_multiply = (total_multiply / data_list.size()).round(2);
		yearly_final_amount_sold = yearly_final_amount_sold + monthly_total_amount_sold;
		yearly_final_total_expense = yearly_final_total_expense + monthly_total_expenses;
		yearly_final_profit = yearly_final_profit + monthly_total_profit;
		final_multiply = final_multiply + monthly_total_multiply;
		sheet_data = sheet_data + new_line + month + ',' + 'Name,Amount Sold,Total Expenses,Profit,Multiply';
		sheet_data = sheet_data + new_line + ',' + 'Total' + ',"' + standalone.curr_formatter(monthly_total_amount_sold) + '","' + standalone.curr_formatter(monthly_total_expenses) + '","' + standalone.curr_formatter(monthly_total_profit) + '",' + monthly_total_multiply + new_line + new_line;
	}
	if(month_count > 0)
	{
		yearly_final_multiply = (final_multiply / month_count).round(2);
	}
	sheet_data = sheet_data + 'Total' + new_line + ',' + 'Amount Sold,Total Expenses,Profit,Multiply' + new_line + ',"' + standalone.curr_formatter(yearly_final_amount_sold) + '","' + standalone.curr_formatter(yearly_final_total_expense) + '","' + standalone.curr_formatter(yearly_final_profit) + '",' + yearly_final_multiply;
}
csv_file_name = sheet_data.toFile("Total Job Analytics" + ".csv");
sendmail
[
	from :zoho.adminuserid
	to :"kazi.ikram678@gmail.com"
	subject :"Total Job Analytics Report"
	message :""
	Attachments :file:csv_file_name
]
resource_id = "fhs0c1c017967416b4f4fa2e7119f54782b16";
csv_resp = zoho.sheet.insertCSV(resource_id,"Sheet1",csv_file_name,1,1,"zoho_sheet_test");
info csv_resp;