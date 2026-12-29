local local1 = 0
if GetChrType(1) ~= -1 and GetJob(1) == 2 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 0) == false and GetChrType(1) ~= 4 or GetChrType(2) ~= -1 and GetJob(2) == 2 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 0) == false and GetChrType(2) ~= 4 then
  local1 = true
else
  local1 = false
end
if CheckGameFlag(1502) == true and CheckGameFlag(1505) == false then
  OffGameFlag(1501)
  OffGameFlag(1503)
  OffGameFlag(1504)
  OnGameFlag(1505)
end
if CheckGameFlag(1505) == true then
  if GetQuestID() ~= -1 and GetQuestID() ~= 71 then
    ChangeScript("/script/sub03/sub_0071d.lbn")
    return
  elseif CheckGameFlag(1503) == true and CheckGameFlag(1501) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0071b.lbn")
    return
  elseif CheckGameFlag(1500) == true and CheckGameFlag(1501) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0071b.lbn")
    return
  elseif CheckGameFlag(1501) == true and IsAllNoClassChangeCheck() == false then
    ChangeScript("/script/sub03/sub_0071d.lbn")
    return
  elseif CheckGameFlag(1504) == true then
    if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
      ChangeScript("/script/sub03/sub_0071j.lbn")
      return
    else
      ChangeScript("/script/sub03/sub_0071d.lbn")
      return
    end
  elseif CheckGameFlag(1500) == true and CheckGameFlag(1501) == true then
    ChangeScript("/script/sub03/sub_0071d.lbn")
    return
  elseif local1 == true then
    ChangeScript("/script/sub03/sub_0071i.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0071b.lbn")
    return
  end
elseif CheckGameFlag(1502) == true then
  ChangeScript("/script/sub03/sub_0071b.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 71 then
  ChangeScript("/script/sub03/sub_0071d.lbn")
  return
elseif CheckGameFlag(1503) == true and CheckGameFlag(1501) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0071f.lbn")
  return
elseif CheckGameFlag(1500) == true and CheckGameFlag(1501) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0071f.lbn")
  return
elseif CheckGameFlag(1501) == true and IsAllNoClassChangeCheck() == false then
  ChangeScript("/script/sub03/sub_0071d.lbn")
  return
elseif CheckGameFlag(1504) == true then
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
    ChangeScript("/script/sub03/sub_0071c.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0071d.lbn")
    return
  end
elseif CheckGameFlag(1500) == true and CheckGameFlag(1501) == true then
  ChangeScript("/script/sub03/sub_0071d.lbn")
  return
elseif GetGameProgress() >= 600 and local1 == true then
  ChangeScript("/script/sub03/sub_0071e.lbn")
  return
else
  ChangeScript("/script/sub03/sub_0071f.lbn")
  return
end
