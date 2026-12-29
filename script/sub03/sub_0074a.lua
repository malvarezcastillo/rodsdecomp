local local1 = 0
if GetChrType(1) ~= -1 and GetJob(1) == 3 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 0) == false or GetChrType(2) ~= -1 and GetJob(2) == 3 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 0) == false then
  local1 = true
else
  local1 = false
end
if CheckGameFlag(1528) == true and CheckGameFlag(1531) == false then
  OffGameFlag(1527)
  OffGameFlag(1529)
  OffGameFlag(1530)
  OffGameFlag(1544)
  OffGameFlag(1545)
  OffGameFlag(1546)
  OffGameFlag(1547)
  OffGameFlag(1548)
  OffGameFlag(1549)
  OffGameFlag(1550)
  OffGameFlag(1551)
  OnGameFlag(1531)
end
if CheckGameFlag(1531) == true then
  if GetQuestID() ~= -1 and GetQuestID() ~= 74 then
    ChangeScript("/script/sub03/sub_0074d.lbn")
    return
  elseif CheckGameFlag(1529) == true and CheckGameFlag(1527) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0074b.lbn")
    return
  elseif CheckGameFlag(1526) == true and CheckGameFlag(1527) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0074b.lbn")
    return
  elseif CheckGameFlag(1527) == true and IsAllNoClassChangeCheck() == false then
    ChangeScript("/script/sub03/sub_0074d.lbn")
    return
  elseif CheckGameFlag(1530) == true then
    if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
      ChangeScript("/script/sub03/sub_0074k.lbn")
      return
    else
      ChangeScript("/script/sub03/sub_0074d.lbn")
      return
    end
  elseif CheckGameFlag(1526) == true and CheckGameFlag(1527) == true then
    ChangeScript("/script/sub03/sub_0074d.lbn")
    return
  elseif local1 == true then
    ChangeScript("/script/sub03/sub_0074j.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0074b.lbn")
    return
  end
elseif CheckGameFlag(1528) == true then
  ChangeScript("/script/sub03/sub_0074b.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 74 then
  ChangeScript("/script/sub03/sub_0074d.lbn")
  return
elseif CheckGameFlag(1529) == true and CheckGameFlag(1527) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0074f.lbn")
  return
elseif CheckGameFlag(1526) == true and CheckGameFlag(1527) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0074f.lbn")
  return
elseif CheckGameFlag(1527) == true and IsAllNoClassChangeCheck() == false then
  ChangeScript("/script/sub03/sub_0074d.lbn")
  return
elseif CheckGameFlag(1530) == true then
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
    ChangeScript("/script/sub03/sub_0074c.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0074d.lbn")
    return
  end
elseif CheckGameFlag(1526) == true and CheckGameFlag(1527) == true then
  ChangeScript("/script/sub03/sub_0074d.lbn")
  return
elseif GetGameProgress() >= 600 and local1 == true then
  ChangeScript("/script/sub03/sub_0074e.lbn")
  return
else
  ChangeScript("/script/sub03/sub_0074f.lbn")
  return
end
