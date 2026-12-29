local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 8 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false and GetChrType(1) ~= 2 or GetChrType(2) ~= -1 and GetJob(2) == 8 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 1) == false and GetChrType(2) ~= 2 then
  local1 = true
end
if CheckGameFlag(1707) == true and CheckGameFlag(1710) == false then
  OffGameFlag(1706)
  OffGameFlag(1708)
  OffGameFlag(1709)
  OnGameFlag(1710)
end
if CheckGameFlag(1710) == true then
  if GetQuestID() ~= -1 and GetQuestID() ~= 81 then
    ChangeScript("/script/sub03/sub_0081d.lbn")
    return
  elseif CheckGameFlag(1708) == true and CheckGameFlag(1706) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0081b.lbn")
    return
  elseif CheckGameFlag(1705) == true and CheckGameFlag(1706) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0081b.lbn")
    return
  elseif CheckGameFlag(1706) == true and IsAllNoClassChangeCheck() == false then
    ChangeScript("/script/sub03/sub_0081d.lbn")
    return
  elseif CheckGameFlag(1709) == true then
    if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
      ChangeScript("/script/sub03/sub_0081j.lbn")
      return
    else
      ChangeScript("/script/sub03/sub_0081d.lbn")
      return
    end
  elseif CheckGameFlag(1705) == true and CheckGameFlag(1706) == true then
    ChangeScript("/script/sub03/sub_0081d.lbn")
    return
  elseif local1 == true then
    ChangeScript("/script/sub03/sub_0081i.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0081b.lbn")
    return
  end
elseif CheckGameFlag(1707) == true then
  ChangeScript("/script/sub03/sub_0081b.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 81 then
  ChangeScript("/script/sub03/sub_0081d.lbn")
  return
elseif CheckGameFlag(1708) == true and CheckGameFlag(1706) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0081f.lbn")
  return
elseif CheckGameFlag(1705) == true and CheckGameFlag(1706) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0081f.lbn")
  return
elseif CheckGameFlag(1706) == true and IsAllNoClassChangeCheck() == false then
  ChangeScript("/script/sub03/sub_0081d.lbn")
  return
elseif CheckGameFlag(1709) == true then
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
    ChangeScript("/script/sub03/sub_0081c.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0081d.lbn")
    return
  end
elseif CheckGameFlag(1705) == true and CheckGameFlag(1706) == true then
  ChangeScript("/script/sub03/sub_0081d.lbn")
  return
elseif GetGameProgress() >= 800 and local1 == true then
  ChangeScript("/script/sub03/sub_0081e.lbn")
  return
else
  ChangeScript("/script/sub03/sub_0081f.lbn")
  return
end
