local local1 = 0
if GetChrType(1) ~= -1 and GetJob(1) == 5 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 0) == false and GetChrType(1) ~= 3 or GetChrType(2) ~= -1 and GetJob(2) == 5 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 0) == false and GetChrType(2) ~= 3 then
  local1 = true
else
  local1 = false
end
if CheckGameFlag(1510) == true and CheckGameFlag(1515) == false then
  OffGameFlag(1509)
  OffGameFlag(1511)
  OffGameFlag(1512)
  OffGameFlag(1513)
  OffGameFlag(1514)
  OnGameFlag(1515)
end
if CheckGameFlag(1515) == true then
  if GetQuestID() ~= -1 and GetQuestID() ~= 72 then
    ChangeScript("/script/sub03/sub_0072d.lbn")
    return
  elseif CheckGameFlag(1511) == true and CheckGameFlag(1509) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0072b.lbn")
    return
  elseif CheckGameFlag(1508) == true and CheckGameFlag(1509) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0072b.lbn")
    return
  elseif CheckGameFlag(1509) == true and IsAllNoClassChangeCheck() == false then
    ChangeScript("/script/sub03/sub_0072d.lbn")
    return
  elseif CheckGameFlag(1512) == true and CheckGameFlag(1513) == true and CheckGameFlag(1514) == true then
    if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
      ChangeScript("/script/sub03/sub_0072k.lbn")
      return
    else
      ChangeScript("/script/sub03/sub_0072d.lbn")
      return
    end
  elseif CheckGameFlag(1508) == true and CheckGameFlag(1509) == true then
    ChangeScript("/script/sub03/sub_0072d.lbn")
    return
  elseif local1 == true then
    ChangeScript("/script/sub03/sub_0072j.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0072b.lbn")
    return
  end
elseif CheckGameFlag(1510) == true then
  ChangeScript("/script/sub03/sub_0072b.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 72 then
  ChangeScript("/script/sub03/sub_0072d.lbn")
  return
elseif CheckGameFlag(1511) == true and CheckGameFlag(1509) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0072f.lbn")
  return
elseif CheckGameFlag(1508) == true and CheckGameFlag(1509) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0072f.lbn")
  return
elseif CheckGameFlag(1509) == true and IsAllNoClassChangeCheck() == false then
  ChangeScript("/script/sub03/sub_0072d.lbn")
  return
elseif CheckGameFlag(1512) == true and CheckGameFlag(1513) == true and CheckGameFlag(1514) == true then
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
    ChangeScript("/script/sub03/sub_0072c.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0072d.lbn")
    return
  end
elseif CheckGameFlag(1508) == true and CheckGameFlag(1509) == true then
  ChangeScript("/script/sub03/sub_0072d.lbn")
  return
elseif GetGameProgress() >= 600 and local1 == true then
  ChangeScript("/script/sub03/sub_0072e.lbn")
  return
else
  ChangeScript("/script/sub03/sub_0072f.lbn")
  return
end
