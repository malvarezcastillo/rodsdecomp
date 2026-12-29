local local1 = 0
if GetChrType(1) ~= -1 and GetJob(1) == 7 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 0) == false or GetChrType(2) ~= -1 and GetJob(2) == 7 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 0) == false then
  local1 = true
else
  local1 = false
end
if CheckGameFlag(1582) == true and CheckGameFlag(1579) == false then
  OffGameFlag(1581)
  OffGameFlag(1583)
  OffGameFlag(1584)
  OnGameFlag(1579)
end
if CheckGameFlag(1579) == true then
  if GetQuestID() ~= -1 and GetQuestID() ~= 76 then
    ChangeScript("/script/sub03/sub_0076d.lbn")
    return
  elseif CheckGameFlag(1583) == true and CheckGameFlag(1581) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0076b.lbn")
    return
  elseif CheckGameFlag(1580) == true and CheckGameFlag(1581) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0076b.lbn")
    return
  elseif CheckGameFlag(1581) == true and IsAllNoClassChangeCheck() == false then
    ChangeScript("/script/sub03/sub_0076d.lbn")
    return
  elseif CheckGameFlag(1584) == true then
    if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
      ChangeScript("/script/sub03/sub_0076k.lbn")
      return
    else
      ChangeScript("/script/sub03/sub_0076d.lbn")
      return
    end
  elseif CheckGameFlag(1580) == true and CheckGameFlag(1581) == true then
    ChangeScript("/script/sub03/sub_0076d.lbn")
    return
  elseif local1 == true then
    ChangeScript("/script/sub03/sub_0076i.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0076b.lbn")
    return
  end
elseif CheckGameFlag(1582) == true then
  ChangeScript("/script/sub03/sub_0076b.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 76 then
  ChangeScript("/script/sub03/sub_0076d.lbn")
  return
elseif CheckGameFlag(1583) == true and CheckGameFlag(1581) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0076f.lbn")
  return
elseif CheckGameFlag(1580) == true and CheckGameFlag(1581) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0076f.lbn")
  return
elseif CheckGameFlag(1581) == true and IsAllNoClassChangeCheck() == false then
  ChangeScript("/script/sub03/sub_0076d.lbn")
  return
elseif CheckGameFlag(1584) == true then
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
    ChangeScript("/script/sub03/sub_0076c.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0076d.lbn")
    return
  end
elseif CheckGameFlag(1580) == true and CheckGameFlag(1581) == true then
  ChangeScript("/script/sub03/sub_0076d.lbn")
  return
elseif GetGameProgress() >= 600 and local1 == true then
  ChangeScript("/script/sub03/sub_0076e.lbn")
  return
else
  ChangeScript("/script/sub03/sub_0076f.lbn")
  return
end
