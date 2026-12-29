local local1 = 0
if GetChrType(1) ~= -1 and GetJob(1) == 4 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 0) == false or GetChrType(2) ~= -1 and GetJob(2) == 4 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 0) == false then
  local1 = true
else
  local1 = false
end
if CheckGameFlag(1520) == true and CheckGameFlag(1523) == false then
  OffGameFlag(1519)
  OffGameFlag(1521)
  OffGameFlag(1522)
  OnGameFlag(1523)
end
if CheckGameFlag(1523) == true then
  if GetQuestID() ~= -1 and GetQuestID() ~= 73 then
    ChangeScript("/script/sub03/sub_0073d.lbn")
    return
  elseif CheckGameFlag(1521) == true and CheckGameFlag(1519) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0073b.lbn")
    return
  elseif CheckGameFlag(1518) == true and CheckGameFlag(1519) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0073b.lbn")
    return
  elseif CheckGameFlag(1519) == true and IsAllNoClassChangeCheck() == false then
    ChangeScript("/script/sub03/sub_0073d.lbn")
    return
  elseif CheckGameFlag(1522) == true then
    if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
      ChangeScript("/script/sub03/sub_0073j.lbn")
      return
    else
      ChangeScript("/script/sub03/sub_0073d.lbn")
      return
    end
  elseif CheckGameFlag(1518) == true and CheckGameFlag(1519) == true then
    ChangeScript("/script/sub03/sub_0073d.lbn")
    return
  elseif local1 == true then
    ChangeScript("/script/sub03/sub_0073i.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0073b.lbn")
    return
  end
elseif CheckGameFlag(1520) == true then
  ChangeScript("/script/sub03/sub_0073b.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 73 then
  ChangeScript("/script/sub03/sub_0073d.lbn")
  return
elseif CheckGameFlag(1521) == true and CheckGameFlag(1519) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0073f.lbn")
  return
elseif CheckGameFlag(1518) == true and CheckGameFlag(1519) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0073f.lbn")
  return
elseif CheckGameFlag(1519) == true and IsAllNoClassChangeCheck() == false then
  ChangeScript("/script/sub03/sub_0073d.lbn")
  return
elseif CheckGameFlag(1522) == true then
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
    ChangeScript("/script/sub03/sub_0073c.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0073d.lbn")
    return
  end
elseif CheckGameFlag(1518) == true and CheckGameFlag(1519) == true then
  ChangeScript("/script/sub03/sub_0073d.lbn")
  return
elseif GetGameProgress() >= 600 and local1 == true then
  ChangeScript("/script/sub03/sub_0073e.lbn")
  return
else
  ChangeScript("/script/sub03/sub_0073f.lbn")
  return
end
