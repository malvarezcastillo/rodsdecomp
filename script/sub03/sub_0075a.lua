local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 6 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 0) == false or GetChrType(2) ~= -1 and GetJob(2) == 6 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 0) == false then
  local1 = true
end
if CheckGameFlag(1536) == true and CheckGameFlag(1541) == false then
  OffGameFlag(1535)
  OffGameFlag(1537)
  OffGameFlag(1538)
  OffGameFlag(1539)
  OffGameFlag(1540)
  OnGameFlag(1541)
end
if CheckGameFlag(1541) == true then
  if GetQuestID() ~= -1 and GetQuestID() ~= 75 then
    ChangeScript("/script/sub03/sub_0075d.lbn")
    return
  elseif CheckGameFlag(1537) == true and CheckGameFlag(1535) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0075b.lbn")
    return
  elseif CheckGameFlag(1534) == true and CheckGameFlag(1535) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0075b.lbn")
    return
  elseif CheckGameFlag(1535) == true and IsAllNoClassChangeCheck() == false then
    ChangeScript("/script/sub03/sub_0075d.lbn")
    return
  elseif CheckGameFlag(1540) == true and local1 == true then
    if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
      ChangeScript("/script/sub03/sub_0075k.lbn")
      return
    else
      ChangeScript("/script/sub03/sub_0075d.lbn")
      return
    end
  elseif CheckGameFlag(1534) == true and local1 == true and CheckGameFlag(1535) == true then
    ChangeScript("/script/sub03/sub_0075d.lbn")
    return
  elseif local1 == true then
    ChangeScript("/script/sub03/sub_0075j.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0075b.lbn")
    return
  end
elseif CheckGameFlag(1536) == true then
  ChangeScript("/script/sub03/sub_0075b.lbn")
  return
elseif CheckGameFlag(1536) == false and GetQuestID() ~= -1 and GetQuestID() ~= 75 then
  ChangeScript("/script/sub03/sub_0075d.lbn")
  return
elseif CheckGameFlag(1537) == true and CheckGameFlag(1535) == false and CheckGameFlag(1540) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0075f.lbn")
  return
elseif CheckGameFlag(1534) == true and CheckGameFlag(1535) == false and CheckGameFlag(1540) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0075f.lbn")
  return
elseif CheckGameFlag(1535) == true and IsAllNoClassChangeCheck() == false then
  ChangeScript("/script/sub03/sub_0075d.lbn")
  return
elseif CheckGameFlag(1540) == true and local1 == true then
  ChangeScript("/script/sub03/sub_0075c.lbn")
  return
elseif CheckGameFlag(1540) == true and local1 == true then
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
    ChangeScript("/script/sub03/sub_0075c.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0075d.lbn")
    return
  end
elseif CheckGameFlag(1534) == true and local1 == true and CheckGameFlag(1535) == true then
  ChangeScript("/script/sub03/sub_0075d.lbn")
  return
elseif GetGameProgress() >= 600 and local1 == true then
  ChangeScript("/script/sub03/sub_0075e.lbn")
  return
else
  ChangeScript("/script/sub03/sub_0075f.lbn")
  return
end
