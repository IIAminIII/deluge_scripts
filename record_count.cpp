void automation.total_record_count_daily_monthly_yearly()
{
    // ---------- config ----------
    PAGE_SIZE = 200;
    MAX_PAGES = 1000;
    monthNames = {"01":"January","02":"February","03":"March","04":"April","05":"May","06":"June",
                  "07":"July","08":"August","09":"September","10":"October","11":"November","12":"December"};

    // ---------- tiny helpers (no shorthand) ----------
    parseDate = function(createdRaw)
    {
        if(createdRaw == null) return null;
        s = createdRaw.toString().trim();
        if(s == "") return null;
        // determine date part
        datePart = s;
        if(s.contains("T"))
        {
            datePart = s.split("T").get(0);
        }
        else
        {
            // if space-separated or simple date
            datePart = s.split(" ").get(0);
        }
        datePart = datePart.trim();
        parts = datePart.split("-");
        if(parts.size() < 3) return null;
        y = parts.get(0);
        m = parts.get(1);
        d = parts.get(2);
        if(m.length() == 1) m = "0" + m;
        if(d.length() == 1) d = "0" + d;
        return {"y":y,"m":m,"d":d};
    };

    ordinal = function(dnum)
    {
        n = 0;
        try
        {
            n = dnum.toLong();
        }
        catch(e)
        {
            return dnum.toString();
        }
        rem100 = n % 100;
        if(rem100 >= 11 && rem100 <= 13)
        {
            suf = "th";
        }
        else
        {
            rem10 = n % 10;
            if(rem10 == 1) suf = "st";
            else if(rem10 == 2) suf = "nd";
            else if(rem10 == 3) suf = "rd";
            else suf = "th";
        }
        return n.toString() + suf;
    };

    ensureMap = function(m, k)
    {
        if(!m.containKey(k))
        {
            m.put(k, Map());
        }
        return m.get(k);
    };

    // ---------- aggregate container ----------
    yearsAgg = Map(); // year -> { total, months: { monthName -> { total, days: { dayLabel -> count } } } }

    // ---------- paging & aggregation ----------
    for each pageIndex in 0..(MAX_PAGES - 1)
    {
        offset = pageIndex * PAGE_SIZE;
        qString = "select Created_Time from Deals where Created_Time is not null order by Created_Time asc limit " + offset.toString() + "," + PAGE_SIZE.toString();
        q = {"select_query": qString};
        resp = invokeurl
        [
            url :"https://www.zohoapis.com/crm/v8/coql"
            type : POST
            parameters : q.toString()
            connection : "crm_module"
        ];
        if(resp == null)
        {
            // no response; return aggregated so far
            return buildFinal(yearsAgg, monthNames);
        }
        records = ifnull(resp.get("data"), List());
        if(records.size() == 0)
        {
            // no more records -> return result
            return buildFinal(yearsAgg, monthNames);
        }

        for each rec in records
        {
            createdRaw = ifnull(rec.get("Created_Time"), rec.get("created_time"));
            parsed = parseDate(createdRaw);
            if(parsed == null) continue;

            y = parsed.get("y");
            mnum = parsed.get("m");
            dnum = parsed.get("d");
            mName = ifnull(monthNames.get(mnum), mnum);
            dayLabel = ordinal(dnum) + " " + mName + " " + y;

            // year entry
            yearEntry = ensureMap(yearsAgg, y);
            currentYearTotal = ifnull(yearEntry.get("total"), 0).toLong();
            yearEntry.put("total", currentYearTotal + 1);

            // months map
            monthsMap = ensureMap(yearEntry, "months");

            // month entry
            monthEntry = ensureMap(monthsMap, mName);
            currentMonthTotal = ifnull(monthEntry.get("total"), 0).toLong();
            monthEntry.put("total", currentMonthTotal + 1);

            // day entry
            daysMap = ensureMap(monthEntry, "days");
            currentDayCount = ifnull(daysMap.get(dayLabel), 0).toLong();
            daysMap.put(dayLabel, currentDayCount + 1);

            // write back updates
            monthEntry.put("days", daysMap);
            monthsMap.put(mName, monthEntry);
            yearEntry.put("months", monthsMap);
            yearsAgg.put(y, yearEntry);
        } // end for each rec
    } // end pages

    // exhausted pages -> return final
    return buildFinal(yearsAgg, monthNames);

    // ---------- final builder ----------
    Map buildFinal(Map yearsAggLocal, Map monthNamesLocal)
    {
        finalResult = Map();
        // collect numeric years, sort descending
        yearKeys = yearsAggLocal.keySet().toList();
        yearNums = list();
        for each ky in yearKeys
        {
            try
            {
                yearNums.add(ky.toLong());
            }
            catch(e)
            {
                // ignore non-numeric keys
            }
        }
        if(yearNums.size() > 0)
        {
            yearNums = yearNums.sort(false); // descending numeric
        }

        for each ynum in yearNums
        {
            y = ynum.toString();
            yEntry = yearsAggLocal.get(y);
            yList = List();

            // year total
            yTotal = ifnull(yEntry.get("total"), 0);
            yList.add({"record_count": yTotal});

            // months in calendar order
            monthOrder = list();
            monthOrder.add("01"); monthOrder.add("02"); monthOrder.add("03"); monthOrder.add("04");
            monthOrder.add("05"); monthOrder.add("06"); monthOrder.add("07"); monthOrder.add("08");
            monthOrder.add("09"); monthOrder.add("10"); monthOrder.add("11"); monthOrder.add("12");

            for each mnum in monthOrder
            {
                mName = monthNamesLocal.get(mnum);
                if(yEntry.get("months").containKey(mName))
                {
                    mEntry = yEntry.get("months").get(mName);
                    mList = List();
                    mTotal = ifnull(mEntry.get("total"), 0);
                    mList.add({"record_count": mTotal});

                    days = ifnull(mEntry.get("days"), Map());
                    // create day order map: dayNumber -> label
                    dayOrder = Map();
                    for each dk in days.keySet()
                    {
                        parts = dk.split(" ");
                        numStr = parts.get(0).replaceAll("[^0-9]", "");
                        if(numStr == null || numStr.trim() == "") numStr = "0";
                        try { dayOrder.put(numStr.toString(), dk); } catch(e) { dayOrder.put("0", dk); }
                    }
                    dayCounts = Map();
                    for each dn in 1..31
                    {
                        keyS = dn.toString();
                        if(dayOrder.containKey(keyS))
                        {
                            lbl = dayOrder.get(keyS);
                            dayCounts.put(lbl, {"record_count": ifnull(days.get(lbl),0)});
                        }
                    }
                    mList.add(dayCounts);
                    mo = Map();
                    mo.put(mName, mList);
                    yList.add(mo);
                }
            }
            finalResult.put(y, yList);
        }

        info finalResult;
        return finalResult;
    }
}
