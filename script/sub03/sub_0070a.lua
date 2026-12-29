local local1 = 0
if GetChrType(1) ~= -1 and GetJob(1) == 1 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 0) == false and GetChrType(1) ~= 2 or GetChrType(2) ~= -1 and GetJob(2) == 1 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 0) == false and GetChrType(2) ~= 2 then
  local1 = true
else
  local1 = false
end
if CheckGameFlag(1492) == true and CheckGameFlag(1497) == false then
  OffGameFlag(1491)
  OffGameFlag(1496)
  OffGameFlag(1495)
  OnGameFlag(1497)
end
if CheckGameFlag(1497) == true then
  if GetQuestID() ~= -1 and GetQuestID() ~= 70 then
    ChangeScript("/script/sub03/sub_0070d.lbn")
    return
  elseif CheckGameFlag(1496) == true and CheckGameFlag(1491) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0070b.lbn")
    return
  elseif CheckGameFlag(1490) == true and CheckGameFlag(1491) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0070b.lbn")
    return
  elseif CheckGameFlag(1491) == true and IsAllNoClassChangeCheck() == false then
    ChangeScript("/script/sub03/sub_0070d.lbn")
    return
  elseif CheckGameFlag(1495) == true then
    if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
      ChangeScript("/script/sub03/sub_0070k.lbn")
      return
    else
      ChangeScript("/script/sub03/sub_0070d.lbn")
      return
    end
  elseif CheckGameFlag(1490) == true and CheckGameFlag(1491) == true then
    ChangeScript("/script/sub03/sub_0070d.lbn")
    return
  elseif local1 == true then
    ChangeScript("/script/sub03/sub_0070j.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0070b.lbn")
    return
  end
elseif CheckGameFlag(1492) == true then
  ChangeScript("/script/sub03/sub_0070b.lbn")
  return
elseif CheckGameFlag(1492) == false and GetQuestID() ~= -1 and GetQuestID() ~= 70 then
  ChangeScript("/script/sub03/sub_0070d.lbn")
  return
elseif CheckGameFlag(1496) == true and CheckGameFlag(1491) == false and CheckGameFlag(1492) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0070f.lbn")
  return
elseif CheckGameFlag(1490) == true and CheckGameFlag(1491) == false and CheckGameFlag(1492) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0070f.lbn")
  return
elseif CheckGameFlag(1491) == true and CheckGameFlag(1492) == false and IsAllNoClassChangeCheck() == false then
  ChangeScript("/script/sub03/sub_0070d.lbn")
  return
elseif CheckGameFlag(1495) == true then
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
    ChangeScript("/script/sub03/sub_0070c.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0070d.lbn")
    return
  end
elseif CheckGameFlag(1490) == true and CheckGameFlag(1491) == true then
  ChangeScript("/script/sub03/sub_0070d.lbn")
  return
elseif GetGameProgress() >= 600 and local1 == true then
  ChangeScript("/script/sub03/sub_0070e.lbn")
  return
else
  ChangeScript("/script/sub03/sub_0070f.lbn")
  return
end
