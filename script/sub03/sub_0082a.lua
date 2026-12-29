local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 9 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false and GetChrType(1) ~= 4 or GetChrType(2) ~= -1 and GetJob(2) == 9 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 1) == false and GetChrType(2) ~= 4 then
  local1 = true
end
if CheckGameFlag(1722) == true and CheckGameFlag(1729) == false then
  OffGameFlag(1721)
  OffGameFlag(1723)
  OffGameFlag(1724)
  OnGameFlag(1729)
end
if CheckGameFlag(1729) == true then
  if GetQuestID() ~= -1 and GetQuestID() ~= 82 then
    ChangeScript("/script/sub03/sub_0082d.lbn")
    return
  elseif CheckGameFlag(1723) == true and CheckGameFlag(1721) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0082b.lbn")
    return
  elseif CheckGameFlag(1720) == true and CheckGameFlag(1721) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0082b.lbn")
    return
  elseif CheckGameFlag(1721) == true and IsAllNoClassChangeCheck() == false then
    ChangeScript("/script/sub03/sub_0082d.lbn")
    return
  elseif CheckGameFlag(1724) == true then
    if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
      ChangeScript("/script/sub03/sub_0082k.lbn")
      return
    else
      ChangeScript("/script/sub03/sub_0082d.lbn")
      return
    end
  elseif CheckGameFlag(1720) == true and CheckGameFlag(1721) == true then
    ChangeScript("/script/sub03/sub_0082d.lbn")
    return
  elseif local1 == true then
    ChangeScript("/script/sub03/sub_0082i.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0082b.lbn")
    return
  end
elseif CheckGameFlag(1722) == true then
  ChangeScript("/script/sub03/sub_0082b.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 82 then
  ChangeScript("/script/sub03/sub_0082d.lbn")
  return
elseif CheckGameFlag(1723) == true and CheckGameFlag(1721) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0082f.lbn")
  return
elseif CheckGameFlag(1720) == true and CheckGameFlag(1721) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0082f.lbn")
  return
elseif CheckGameFlag(1721) == true and IsAllNoClassChangeCheck() == false then
  ChangeScript("/script/sub03/sub_0082d.lbn")
  return
elseif CheckGameFlag(1724) == true then
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
    ChangeScript("/script/sub03/sub_0082c.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0082d.lbn")
    return
  end
elseif CheckGameFlag(1720) == true and CheckGameFlag(1721) == true then
  ChangeScript("/script/sub03/sub_0082d.lbn")
  return
elseif GetGameProgress() >= 800 and local1 == true then
  ChangeScript("/script/sub03/sub_0082e.lbn")
  return
else
  ChangeScript("/script/sub03/sub_0082f.lbn")
  return
end
