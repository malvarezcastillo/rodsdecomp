local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 14 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false or GetChrType(2) ~= -1 and GetJob(2) == 14 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 1) == false then
  local1 = true
end
if CheckGameFlag(1827) == true and CheckGameFlag(1829) == false then
  OffGameFlag(1826)
  OffGameFlag(1828)
  OffGameFlag(1830)
  OnGameFlag(1829)
end
if CheckGameFlag(1829) == true then
  if GetQuestID() ~= -1 and GetQuestID() ~= 87 then
    ChangeScript("/script/sub03/sub_0087d.lbn")
    return
  elseif CheckGameFlag(1828) == true and CheckGameFlag(1826) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0087b.lbn")
    return
  elseif CheckGameFlag(1825) == true and CheckGameFlag(1826) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0087b.lbn")
    return
  elseif CheckGameFlag(1826) == true and IsAllNoClassChangeCheck() == false then
    ChangeScript("/script/sub03/sub_0087d.lbn")
    return
  elseif CheckGameFlag(1830) == true then
    if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
      ChangeScript("/script/sub03/sub_0087k.lbn")
      return
    else
      ChangeScript("/script/sub03/sub_0087d.lbn")
      return
    end
  elseif CheckGameFlag(1825) == true and CheckGameFlag(1826) == true then
    ChangeScript("/script/sub03/sub_0087d.lbn")
    return
  elseif local1 == true then
    ChangeScript("/script/sub03/sub_0087i.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0087b.lbn")
    return
  end
elseif CheckGameFlag(1827) == true then
  ChangeScript("/script/sub03/sub_0087b.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 87 then
  ChangeScript("/script/sub03/sub_0087d.lbn")
  return
elseif CheckGameFlag(1828) == true and CheckGameFlag(1826) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0087f.lbn")
  return
elseif CheckGameFlag(1825) == true and CheckGameFlag(1826) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0087f.lbn")
  return
elseif CheckGameFlag(1826) == true and IsAllNoClassChangeCheck() == false then
  ChangeScript("/script/sub03/sub_0087d.lbn")
  return
elseif CheckGameFlag(1830) == true then
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
    ChangeScript("/script/sub03/sub_0087c.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0087d.lbn")
    return
  end
elseif CheckGameFlag(1825) == true and CheckGameFlag(1826) == true then
  ChangeScript("/script/sub03/sub_0087d.lbn")
  return
elseif GetGameProgress() >= 800 and local1 == true then
  ChangeScript("/script/sub03/sub_0087e.lbn")
  return
else
  ChangeScript("/script/sub03/sub_0087f.lbn")
  return
end
